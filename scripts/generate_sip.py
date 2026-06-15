#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""
SIP 绑定代码生成器 — 从 Clang API 数据库自动生成 SIP 绑定代码

支持三层自动生成:
  L1: 骨架代码 (类声明、继承关系、枚举定义、静态常量)
  L2: 简单方法 (基础类型参数/返回值，1:1 C++ → SIP 映射)
  L3: 模式匹配 (Out参数检测、数组模式、工厂方法)

用法:
    python scripts/generate_sip.py                           \
        --api-db build/api_database.json                      \
        --bindings build/existing_bindings.json               \
        --output-dir build/generated_sip/                     \
        --priority high,medium                                \
        --level L1,L2
"""

from __future__ import annotations

import argparse
import json
import os
import re
import sys
from collections import defaultdict
from typing import Any, Dict, List, Optional, Set, Tuple


# ---------------------------------------------------------------------------
# C++ → SIP 类型映射表
# ---------------------------------------------------------------------------

# 基础类型: C++ → SIP (直接映射，不需要转换)
DIRECT_TYPE_MAP = {
    "void": "void",
    "bool": "bool",
    "char": "char",
    "int": "int",
    "short": "short",
    "long": "long",
    "float": "float",
    "double": "double",
    "unsigned int": "int",
    "unsigned short": "int",
    "unsigned long": "int",
    "unsigned char": "int",
    "size_t": "int",
    "FbxInt64": "FbxInt64",
    "FbxUInt64": "FbxUInt64",
}

# FBX 类型 → SIP (类指针)
FBX_CLASS_POINTER_MAP = {
    # Dynamic
    "FbxManager*": "FbxManager",
    "FbxScene*": "FbxScene",
    "FbxNode*": "FbxNode",
    "FbxMesh*": "FbxMesh",
    "FbxObject*": "FbxObject",
    "FbxProperty*": "FbxProperty",
    "FbxString*": "FbxString",
    "FbxTime*": "FbxTime",
    "FbxMatrix*": "FbxMatrix",
    "FbxAMatrix*": "FbxAMatrix",
}

# 需要 %MethodCode 包装的类型模式
NEEDS_METHOD_CODE_PATTERNS = [
    r"\*",           # 原始指针返回（非 Fbx 类）
    r"&$",           # 引用返回
    r"void\s*\*",    # void* 返回
    r"const\s+char\s*\*",  # const char* （可能需要字符串转换）
]

# SIP 特殊返回类型
SIP_PYTHON_RETURN_TYPES = {
    "SIP_PYLIST": "list",
    "SIP_PYDICT": "dict",
    "SIP_PYTUPLE": "tuple",
    "SIP_PYOBJECT": "object",
}

# 不应暴露给 Python 的方法名
SKIP_METHOD_NAMES = {
    # 运算符（SIP 中需要特殊处理）
    # 保留这些用于将来扩展
}

# 不应暴露给 Python 的访问修饰符
SKIP_ACCESS = {"private", "protected"}


def classify_sip_type(cpp_type: str) -> Dict[str, str]:
    """将 C++ 类型分类为 SIP 类型，返回映射信息。"""
    cpp_type = cpp_type.strip()

    result = {
        "original": cpp_type,
        "clean": cpp_type,
        "is_const": False,
        "is_reference": False,
        "is_pointer": False,
        "sip_type": cpp_type,
        "needs_method_code": False,
        "annotations": [],
    }

    # 移除前导 const
    working = cpp_type
    if working.startswith("const "):
        result["is_const"] = True
        working = working[6:]

    # 尾随 & (reference)
    if working.endswith("&"):
        result["is_reference"] = True
        working = working.rstrip("&").strip()

    # 尾随 * (pointer) — 保留在 sip_type 中
    if working.endswith("*"):
        result["is_pointer"] = True
        # 对于指针，保留 * 在类型中

    result["clean"] = working
    clean_noptr = working.rstrip("*").strip()

    # 直接类型映射
    if working in DIRECT_TYPE_MAP:
        result["sip_type"] = DIRECT_TYPE_MAP[working]
        return result
    if clean_noptr in DIRECT_TYPE_MAP:
        result["sip_type"] = clean_noptr + ("*" if result["is_pointer"] else "")
        return result

    # Fbx 类指针映射
    if working in FBX_CLASS_POINTER_MAP:
        result["sip_type"] = FBX_CLASS_POINTER_MAP[working]
        return result

    # const char*
    if working == "const char*":
        result["sip_type"] = "const char*"
        return result

    # Fbx* 类（指针类型 → 保留 *，匹配现有 SIP 风格）
    if clean_noptr.startswith("Fbx") and result["is_pointer"]:
        result["sip_type"] = clean_noptr + " *"
        return result

    # char* → const char* (常见于 Create 方法的 name 参数)
    if working == "char*" or working == "char *":
        result["sip_type"] = "const char *"
        return result

    # FbxClass::NestedType → 保留原类型（由 _simplify_qualified_type 进一步处理）
    if "::" in working:
        prefix = working.split("::")[0]
        if prefix.startswith("Fbx"):
            result["sip_type"] = working  # 保留完全限定名
            result["needs_context"] = True
            return result

    # Fbx* 模板类型
    if working.startswith("Fbx"):
        result["sip_type"] = working
        return result

    # 未知的 Fbx 引用类型 → int (安全回退)
    if working.startswith("Fbx"):
        result["sip_type"] = "int"
        return result

    # 默认：保留原类型
    result["sip_type"] = working

    # 需要 MethodCode 的情况（仅指针和非 const 引用）
    if result["is_pointer"] and not working.startswith("Fbx") and working != "const char*":
        result["needs_method_code"] = True
    if result["is_reference"] and not result["is_const"]:
        result["annotations"].append("Out")
        result["needs_method_code"] = True

    return result


def generate_sip_method(method: dict, indent: str = "    ",
                        class_name: str = "") -> Optional[str]:
    """生成单个方法的 SIP 绑定代码。"""
    name = method.get("name", "")
    if not name:
        return None

    # 跳过不应暴露的方法
    if name in SKIP_METHOD_NAMES:
        return None
    if method.get("access", "public") in SKIP_ACCESS:
        return None

    # 跳过非公开方法
    access = method.get("access", "public")
    if access != "public":
        return None

    # 构造函数和析构函数
    is_ctor = method.get("is_constructor", False)
    is_dtor = method.get("is_destructor", False)

    # 处理返回类型 — 支持局部类型名简化
    if is_ctor or is_dtor:
        return_type = ""
    else:
        ret_info = classify_sip_type(method.get("return_type", "void"))
        return_type = _simplify_qualified_type(ret_info["sip_type"], class_name)

    # 处理参数
    params = []
    for idx, param in enumerate(method.get("parameters", [])):
        ptype = param.get("type", "")
        pname = param.get("name", "")

        if not ptype:
            continue

        param_info = classify_sip_type(ptype)
        sip_param_type = _simplify_qualified_type(param_info["sip_type"], class_name)
        annotations = " ".join(f"/{a}/" for a in param_info.get("annotations", []))

        # 使用参数名或生成默认名
        if not pname:
            pname = f"arg{idx}"

        params.append(f"{sip_param_type} {pname} {annotations}".strip())

    # 方法修饰符
    modifiers = set()
    if method.get("is_static"):
        modifiers.add("static")
    if method.get("is_virtual") and not is_ctor and not is_dtor:
        modifiers.add("virtual")

    is_const = method.get("is_const", False)

    # 构建方法签名
    params_str = ", ".join(params)

    if is_ctor:
        line = f"{indent}{name}({params_str});"
    elif is_dtor:
        virtual_prefix = "virtual " if method.get("is_virtual") else ""
        line = f"{indent}{virtual_prefix}~{name[1:] if name.startswith('~') else name}();"
    else:
        mod_str = " ".join(sorted(modifiers))
        const_str = " const" if is_const else ""
        prefix = f"{mod_str} " if mod_str else ""
        line = f"{indent}{prefix}{return_type} {name}({params_str}){const_str};"
        line = re.sub(r"\s+", " ", line).strip()

    return line


def _simplify_qualified_type(sip_type: str, class_name: str) -> str:
    """简化完全限定类型名。Class::NestedType → NestedType（本类）或 int（外部类）。"""
    if "::" in sip_type:
        prefix, rest = sip_type.split("::", 1)
        if class_name and prefix == class_name:
            return rest  # 本类的嵌套类型 → 使用短名
        else:
            return "int"  # 外部类的嵌套类型 → 回退为 int
    return sip_type


def generate_sip_enum(enum: dict, indent: str = "    ") -> Optional[str]:
    """生成枚举的 SIP 绑定代码。"""
    name = enum.get("name", "(anonymous)")
    if name == "(anonymous)":
        return None

    values = enum.get("values", [])
    if not values:
        return None

    lines = []
    lines.append(f"{indent}enum {name}")
    lines.append(f"{indent}{{")

    for val in values:
        val_name = val.get("name", "")
        val_value = val.get("value")
        if val_value is not None:
            lines.append(f"{indent}    {val_name} = {val_value},")
        else:
            lines.append(f"{indent}    {val_name},")

    lines.append(f"{indent}}};")
    return "\n".join(lines)


def generate_sip_class(cls_info: dict, level: str = "L2") -> Optional[str]:
    """为单个类生成完整的 SIP 绑定代码。"""
    class_name = cls_info.get("name", "")
    if not class_name:
        return None

    all_methods = cls_info.get("methods", []) + cls_info.get("static_methods", [])

    # L3: 模式检测
    factory_methods = _detect_factory_methods(all_methods, class_name)
    count_get_pairs = _detect_count_get_pairs(all_methods)
    pointer_count_pairs = _detect_pointer_count_pairs(all_methods)
    out_params = _detect_out_parameters(all_methods)

    # 基类
    bases = cls_info.get("bases", [])
    bases_str = ", ".join(
        b["name"].replace("public ", "") for b in bases
        if b.get("access", "public") == "public"
    )

    # 类声明行
    class_annotations = []
    if cls_info.get("is_abstract"):
        class_annotations.append("/NoDefaultCtors/")

    annot_str = " " + " ".join(class_annotations) if class_annotations else ""
    if bases_str:
        class_decl = f"class {class_name}{annot_str} : {bases_str}"
    else:
        class_decl = f"class {class_name}{annot_str}"

    # 如果是 struct
    if cls_info.get("is_struct"):
        class_decl = f"struct {class_name}"

    lines = []
    lines.append(class_decl)
    lines.append("{")

    # L1: 枚举定义
    first_section = True
    for enum in cls_info.get("enums", []):
        enum_code = generate_sip_enum(enum)
        if enum_code:
            if first_section:
                lines.append("public:")
                first_section = False
            lines.append(enum_code)

    has_public = bool(cls_info.get("methods") or cls_info.get("enums") or cls_info.get("static_methods"))
    if has_public and first_section:
        lines.append("public:")

    # L1: 静态常量
    for const in cls_info.get("constants", []):
        const_name = const.get("name", "")
        const_type = classify_sip_type(const.get("type", "int"))["sip_type"]
        lines.append(f"    static const {const_type} {const_name};")

    # L2/L3: 静态方法
    for method in cls_info.get("static_methods", []):
        method_code = generate_sip_method(method, class_name=class_name)
        if method_code:
            # L3: 添加工厂方法标注
            if method["name"] in factory_methods:
                method_code = method_code.rstrip(";") + " /Factory/;"
            lines.append(method_code)

    # L2/L3: 实例方法 + L3 模式替换
    public_methods = []
    protected_methods = []

    for method in cls_info.get("methods", []):
        method_name = method["name"]

        # 将构造函数和析构函数归入 protected
        if method.get("is_constructor") or method.get("is_destructor"):
            protected_methods.append(method)
            continue

        # L3: 如果是 GetCount+GetItem 模式中的 GetItem，替换为索引器
        if method_name in count_get_pairs and level in ("L2", "L3"):
            public_methods.append(("indexer", method, count_get_pairs[method_name]))
            continue

        # L3: 如果是指针+计数模式的 GetData 方法，添加 %MethodCode
        needs_python_wrapper = method_name in pointer_count_pairs
        public_methods.append(("method", method,
                               pointer_count_pairs.get(method_name) if needs_python_wrapper else None))

    for entry in public_methods:
        if entry[0] == "indexer":
            _, method, count = entry
            lines.append(_generate_indexer(method, count))
        elif entry[0] == "method":
            _, method, count_method = entry
            method_code = generate_sip_method(method, class_name=class_name)
            if method_code:
                if count_method and level in ("L2", "L3"):
                    lines.append(_generate_python_list_wrapper(method, count_method))
                else:
                    lines.append(method_code)

    # 将析构函数放入 protected 区域（跳过构造函数 — FBX 类通过工厂模式 Create() 构建）
    dtor_only = [m for m in protected_methods if m.get("is_destructor")]
    if dtor_only:
        lines.append("protected:")
        for method in dtor_only:
            lines.append(f"    virtual ~{cls_info['name']}();")
        lines.append("")

    # 关闭类
    lines.append("};")
    return "\n".join(lines)


# ---------------------------------------------------------------------------
# L3 模式检测辅助函数
# ---------------------------------------------------------------------------

def _detect_factory_methods(all_methods: List[dict], class_name: str) -> Set[str]:
    """检测工厂方法：static ClassName* Create(...)"""
    factory = set()
    for m in all_methods:
        if not m.get("is_static", False):
            continue
        ret = m.get("return_type", "")
        if ret.startswith(class_name) and m["name"] == "Create":
            factory.add(m["name"])
    return factory


def _detect_count_get_pairs(all_methods: List[dict]) -> Dict[str, str]:
    """检测 GetXCount() + GetX(int) 模式。
    返回: {get_item_name: count_method_name}
    """
    pairs = {}
    method_names = {m["name"] for m in all_methods}

    for m in all_methods:
        name = m["name"]
        # 匹配 GetX(int) 模式
        if name.startswith("Get") and len(m.get("parameters", [])) == 1:
            param = m["parameters"][0]
            if param["type"] in ("int", "unsigned int"):
                # 查找对应的 GetXCount()
                count_name = name + "Count"
                if count_name in method_names:
                    pairs[name] = count_name
    return pairs


def _detect_pointer_count_pairs(all_methods: List[dict]) -> Dict[str, str]:
    """检测指针返回 + 计数方法模式。
    例如: int* GetPolygonVertices() + int GetPolygonVertexCount()
    返回: {data_method_name: count_method_name}
    """
    pairs = {}
    method_names = {m["name"] for m in all_methods}

    for m in all_methods:
        ret = m.get("return_type", "")
        if not ("*" in ret and not ret.startswith("Fbx")):
            continue
        name = m["name"]
        # 查找对应的 Count 方法
        count_candidates = [
            name + "Count",
            name.replace("Get", "Get") + "Count",
            # 例如 GetPolygonVertices → GetPolygonVertexCount
            name.rstrip("s") + "Count",
        ]
        for cc in count_candidates:
            if cc in method_names:
                pairs[name] = cc
                break
    return pairs


def _detect_out_parameters(all_methods: List[dict]) -> Set[str]:
    """检测 /Out/ 参数（非 const 引用参数）。"""
    out_methods = set()
    for m in all_methods:
        for p in m.get("parameters", []):
            ptype = p.get("type", "")
            if "&" in ptype and not ptype.startswith("const"):
                out_methods.add(m["name"])
                break
    return out_methods


def _generate_indexer(method: dict, count_method: str) -> str:
    """为 GetX(int) 方法生成 Python 风格的索引器包装。"""
    name = method["name"]
    param = method.get("parameters", [{}])[0]
    pname = param.get("name", "index")
    ret_type = classify_sip_type(method.get("return_type", "void"))["sip_type"]

    return f"""\
    {ret_type} {name}(int {pname}) const;
%MethodCode
    if (a0 < 0 || a0 >= sipCpp->{count_method}())
    {{
        PyErr_SetString(PyExc_IndexError, "index out of range");
        sipIsErr = 1;
    }}
    else
    {{
        sipRes = ...; // TODO: copy value from sipCpp->{name}(a0)
    }}
%End"""


def _generate_python_list_wrapper(method: dict, count_method: str) -> str:
    """为返回数组指针的方法生成 Python list 包装。"""
    name = method["name"]
    ret_type = classify_sip_type(method.get("return_type", "void"))["sip_type"]

    return f"""\
    SIP_PYLIST {name}();
%MethodCode
    // TODO: Verify types — auto-generated wrapper
    int count = sipCpp->{count_method}();
    if ((sipRes = PyList_New(count)) == NULL)
        return NULL;
    auto data = sipCpp->{name}();
    for (int i = 0; i < count; ++i)
    {{
        PyList_SET_ITEM(sipRes, i, SIPLong_FromLong(data[i]));
    }}
%End"""


def generate_module_file(classes: List[dict], header_name: str) -> str:
    """生成包含多个类的模块 .sip 文件。"""
    lines = []
    lines.append(f"// Auto-generated SIP bindings for: {header_name}")
    lines.append(f"// Generated by scripts/generate_sip.py")
    lines.append(f"// TODO: Review and verify before use")
    lines.append("")

    for cls_info in classes:
        # 添加注释
        cls_name = cls_info.get("name", "Unknown")
        n_methods = len(cls_info.get("methods", [])) + len(cls_info.get("static_methods", []))
        lines.append(f"// {cls_name}: {n_methods} methods")
        lines.append(f"// header: {cls_info.get('header', '?')}")
        lines.append("")

        # 生成类代码
        class_code = generate_sip_class(cls_info, level="L2")
        if class_code:
            lines.append(class_code)
            lines.append("")

    return "\n".join(lines)


# ---------------------------------------------------------------------------
# 差异分析
# ---------------------------------------------------------------------------

def analyze_gaps(api_db: dict, bindings_db: dict,
                 priority_filter: Set[str] = None) -> Dict[str, List[dict]]:
    """分析需要生成 SIP 绑定的缺失类，按头文件分组。

    返回: {header_name: [class_info, ...]}
    """
    fbx_classes = api_db.get("classes", {})
    sip_class_names = set(bindings_db.get("classes", {}).keys())

    from gap_report import classify_priority

    # 按头文件分组缺失类
    by_header: Dict[str, List[dict]] = defaultdict(list)

    for full_name, cls_info in fbx_classes.items():
        short_name = full_name.split("::")[-1]

        # 跳过已绑定的类
        if short_name in sip_class_names:
            continue

        # 检查优先级过滤
        priority = classify_priority(cls_info.get("header", ""))
        if priority_filter and priority not in priority_filter:
            continue

        # 计算缺失的方法（对于已有部分绑定的类）
        missing_methods = []
        methods_needing_code = []

        sip_class = bindings_db.get("classes", {}).get(short_name)
        if sip_class:
            sip_method_names = {m["name"] for m in sip_class.get("methods", [])} | \
                               {m["name"] for m in sip_class.get("static_methods", [])}
            for m in cls_info.get("methods", []):
                if m["name"] not in sip_method_names:
                    missing_methods.append(m)
            for m in cls_info.get("static_methods", []):
                if m["name"] not in sip_method_names:
                    missing_methods.append(m)
        else:
            missing_methods = cls_info.get("methods", []) + cls_info.get("static_methods", [])

        # 标记需要 MethodCode 的方法
        for m in missing_methods:
            ret_info = classify_sip_type(m.get("return_type", "void"))
            if ret_info["needs_method_code"]:
                methods_needing_code.append(m["name"])

        header = cls_info.get("header", "unknown")
        by_header[header].append({
            **cls_info,
            "priority": priority,
            "missing_methods": missing_methods,
            "methods_needing_code": methods_needing_code,
        })

    return dict(by_header)


# ---------------------------------------------------------------------------
# 文件命名
# ---------------------------------------------------------------------------

def header_to_sip_filename(header: str) -> str:
    """将 FBX SDK 头文件路径转换为 SIP 文件名。
    例如: fbxsdk/core/fbxemitter.h → fbxemitter.sip
    """
    basename = os.path.basename(header)
    name = os.path.splitext(basename)[0]
    # 确保小写一致性
    return f"{name.lower()}.sip"


# ---------------------------------------------------------------------------
# 命令行入口
# ---------------------------------------------------------------------------

def main():
    parser = argparse.ArgumentParser(
        description="SIP 绑定代码生成器 — 从 Clang API 数据库生成 SIP 绑定"
    )
    parser.add_argument("--api-db", required=True, help="FBX API 数据库 JSON")
    parser.add_argument("--bindings", required=True, help="现有绑定 JSON")
    parser.add_argument("--output-dir", "-o", default="build/generated_sip",
                        help="输出目录 (默认: build/generated_sip/)")
    parser.add_argument("--priority", default="high,medium",
                        help="优先级别过滤: high,medium,low (逗号分隔)")
    parser.add_argument("--level", default="L2",
                        help="生成级别: L1, L2, L3 (逗号分隔)")
    parser.add_argument("--dry-run", "-n", action="store_true",
                        help="仅显示将生成的文件列表，不实际生成")
    args = parser.parse_args()

    # 解析过滤器
    priorities = set(p.strip() for p in args.priority.split(","))
    levels = set(l.strip() for l in args.level.split(","))

    # 加载数据
    print("正在加载数据...")
    with open(args.api_db, "r", encoding="utf-8") as f:
        api_db = json.load(f)
    with open(args.bindings, "r", encoding="utf-8") as f:
        bindings_db = json.load(f)

    # 分析差距
    print("正在分析差距...")
    gaps_by_header = analyze_gaps(api_db, bindings_db, priority_filter=priorities)

    total_classes = sum(len(classes) for classes in gaps_by_header.values())
    print(f"找到 {total_classes} 个缺失类 ({len(gaps_by_header)} 个头文件)\n")

    if args.dry_run:
        print("=== 待生成的文件 (dry run) ===")
        for header, classes in sorted(gaps_by_header.items()):
            filename = header_to_sip_filename(header)
            class_names = [c["name"] for c in classes]
            print(f"  {filename}: {', '.join(class_names)}")
        print(f"\n共 {len(gaps_by_header)} 个文件, {total_classes} 个类")
        return

    # 生成文件
    output_dir = os.path.abspath(args.output_dir)
    os.makedirs(output_dir, exist_ok=True)

    generated_files = []
    for header, classes in sorted(gaps_by_header.items()):
        filename = header_to_sip_filename(header)
        filepath = os.path.join(output_dir, filename)

        # 生成模块内容
        content = generate_module_file(classes, header)

        with open(filepath, "w", encoding="utf-8", newline="\r\n") as f:
            f.write(content)

        class_names = [c["name"] for c in classes]
        priority = classes[0].get("priority", "?")
        generated_files.append((filename, len(classes), priority, class_names))
        print(f"  [OK] {filename}: {len(classes)} 类 [{priority}]")

    # 摘要
    print(f"\n生成完成!")
    print(f"  输出目录:   {output_dir}")
    print(f"  文件数量:   {len(generated_files)}")
    print(f"  类数量:     {total_classes}")
    by_pri = defaultdict(int)
    for _, count, pri, _ in generated_files:
        by_pri[pri] += count
    for pri in ["high", "medium", "low"]:
        if by_pri[pri]:
            print(f"    - {pri}: {by_pri[pri]}")

    print(f"\n下一步:")
    print(f"  1. 审查生成的 SIP 文件 (标记 TODO 的部分)")
    print(f"  2. 将文件复制到 sip/ 目录")
    print(f"  3. 在 sip/fbx_module.sip 中添加 %Include")
    print(f"  4. 运行: python PythonBindings.py Python3_x64 buildsip")


if __name__ == "__main__":
    main()
