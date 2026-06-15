#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""
SIP 绑定解析器 — 解析现有 .sip 文件，提取已有绑定信息

从 sip/ 目录下的所有 .sip 文件中提取：
- 已绑定的类、基类关系
- 已绑定的方法签名
- 已绑定的枚举定义
- 自定义 %MethodCode 标注的方法

用法:
    python scripts/sip_parser.py                           \
        --sip-dir sip/                                      \
        --output build/existing_bindings.json
"""

from __future__ import annotations

import argparse
import json
import os
import re
import sys
from pathlib import Path
from typing import Any, Dict, List, Optional, Set, Tuple


# ---------------------------------------------------------------------------
# SIP 词法/语法模式
# ---------------------------------------------------------------------------

# 匹配类声明: class ClassName : BaseClass1, BaseClass2
RE_CLASS_DECL = re.compile(
    r'^\s*class\s+(\w+)\s*(?::\s*(.+?))?\s*$'
)

# 匹配 struct 声明
RE_STRUCT_DECL = re.compile(
    r'^\s*struct\s+(\w+)\s*(?::\s*(.+?))?\s*$'
)

# 匹配方法声明 (简化版)
# 格式: [static] [virtual] ReturnType MethodName(params...) [const];
# 或: SIP_PYLIST MethodName(params...);
RE_METHOD = re.compile(
    r'^\s*'
    r'(?:static\s+)?'
    r'(?:virtual\s+)?'
    r'([\w:*&<>\s]+?)\s+'       # 返回类型
    r'(\w+|operator[^\s(]+)'     # 方法名
    r'\s*\(([^)]*)\)'            # 参数列表
    r'\s*(const)?'               # const 修饰
    r'\s*;'
)

# 匹配 %MethodCode 块
RE_METHOD_CODE = re.compile(
    r'%\s*MethodCode\s*$'
)

# 匹配 %ConvertToSubClassCode 块
RE_CONVERT_CODE = re.compile(
    r'%\s*ConvertToSubClassCode\s*$'
)

# 匹配枚举声明
RE_ENUM = re.compile(
    r'^\s*enum\s+(\w*)\s*\{?\s*$'
)

# 匹配枚举值
RE_ENUM_VALUE = re.compile(
    r'^\s*(\w+)\s*(?:=\s*(.+?))?\s*,?\s*$'
)

# 匹配 SIP 标注
# 例如: /Out/, /NoDefaultCtors/, /Transfer/, /Factory/, /ReleaseGIL/
RE_ANNOTATION = re.compile(
    r'/(Out|NoDefaultCtors|Transfer|Factory|ReleaseGIL|KeepReference|Encoding|AllowNone|GetWrapper|DocType|NoCopy)/'
)

# 匹配 %Include 指令
RE_INCLUDE = re.compile(
    r'^\s*%Include\s+(\S+)'
)

# 匹配 %ConvertToTypeCode / %ConvertFromTypeCode
RE_CONVERT_TYPE = re.compile(
    r'%\s*Convert(To|From)TypeCode\s*$'
)

# 匹配 SIP_PY* 返回类型（需要自定义 %MethodCode）
SIP_PYTHON_TYPES = {
    "SIP_PYLIST", "SIP_PYDICT", "SIP_PYTUPLE",
    "SIP_PYOBJECT", "SIP_PYSLICE",
}


def parse_sip_file(filepath: str) -> dict:
    """解析单个 .sip 文件，返回其绑定信息。"""
    result = {
        "file": os.path.basename(filepath),
        "path": filepath,
        "classes": [],
        "enums": [],
        "includes": [],
        "has_module_header_code": False,
        "has_convert_subclass_code": False,
    }

    with open(filepath, "r", encoding="utf-8", errors="replace") as f:
        lines = f.readlines()

    i = 0
    n = len(lines)
    current_class = None
    current_enum = None
    in_method_code = False
    in_convert_subclass = False
    in_convert_type = False
    brace_depth = 0

    while i < n:
        line = lines[i].rstrip()

        # 跳过空行和注释
        if not line or line.strip().startswith("//") or line.strip().startswith("/*"):
            i += 1
            continue

        # 检测 %MethodCode / %ConvertToSubClassCode 块
        if RE_METHOD_CODE.match(line):
            in_method_code = True
            # 记录上一个方法需要自定义代码
            if current_class and current_class.get("methods"):
                current_class["methods"][-1]["has_method_code"] = True
            i += 1
            continue
        elif RE_CONVERT_CODE.match(line):
            in_convert_subclass = True
            result["has_convert_subclass_code"] = True
            i += 1
            continue
        elif RE_CONVERT_TYPE.match(line):
            in_convert_type = True
            i += 1
            continue

        # 检测 %End 结束块
        if line.strip() == "%End":
            in_method_code = False
            in_convert_subclass = False
            in_convert_type = False
            i += 1
            continue

        # 在代码块内，跳过
        if in_method_code or in_convert_subclass or in_convert_type:
            i += 1
            continue

        # 检测 %Include
        inc_match = RE_INCLUDE.match(line)
        if inc_match:
            result["includes"].append(inc_match.group(1))
            i += 1
            continue

        # 检测 %ModuleHeaderCode
        if line.strip().startswith("%ModuleHeaderCode"):
            result["has_module_header_code"] = True
            i += 1
            continue

        # 检测类声明
        class_match = RE_CLASS_DECL.match(line)
        if class_match:
            class_name = class_match.group(1)
            bases_str = class_match.group(2) or ""

            # 检查类声明行上是否有标注
            annotations = RE_ANNOTATION.findall(line)

            # 解析基类
            bases = []
            if bases_str:
                # 排除 SIP 标注
                bases_clean = RE_ANNOTATION.sub("", bases_str)
                for base in bases_clean.split(","):
                    base = base.strip()
                    # 跳过访问修饰符 (public/private/protected)
                    for access in ["public ", "private ", "protected "]:
                        if base.startswith(access):
                            base = base[len(access):].strip()
                    if base:
                        bases.append(base)

            current_class = {
                "name": class_name,
                "bases": bases,
                "annotations": annotations,
                "methods": [],
                "enums": [],
                "static_methods": [],
                "constructors": [],
            }
            brace_depth = 0
            i += 1

            # 处理多行类声明（如带标注的）
            while i < n and not lines[i].rstrip().startswith("{"):
                next_line = lines[i].rstrip()
                if next_line:
                    annotations.extend(RE_ANNOTATION.findall(next_line))
                i += 1
            if i < n and lines[i].rstrip().startswith("{"):
                i += 1
            continue

        # 检测 struct 声明
        struct_match = RE_STRUCT_DECL.match(line)
        if struct_match:
            struct_name = struct_match.group(1)
            current_class = {
                "name": struct_name,
                "bases": [],
                "annotations": [],
                "methods": [],
                "static_methods": [],
                "constructors": [],
                "enums": [],
                "is_struct": True,
            }
            brace_depth = 0
            i += 1
            while i < n and not lines[i].rstrip().startswith("{"):
                i += 1
            if i < n and lines[i].rstrip().startswith("{"):
                i += 1
            continue

        # 检测枚举声明
        enum_match = RE_ENUM.match(line)
        if enum_match and not line.strip().endswith(";"):
            enum_name = enum_match.group(1) or "(anonymous)"

            # 获取访问修饰符（从前面的行推断）
            access = "public"
            # 简单回溯查找 public/private/protected
            for j in range(i - 1, max(i - 5, 0), -1):
                prev = lines[j].strip()
                if prev.endswith(":"):
                    if "public" in prev:
                        access = "public"
                    elif "private" in prev:
                        access = "private"
                    elif "protected" in prev:
                        access = "protected"
                    break

            if current_class is not None:
                current_enum = {"name": enum_name, "access": access, "values": [], "in_class": current_class["name"]}
            else:
                current_enum = {"name": enum_name, "access": access, "values": []}
            i += 1
            continue

        # 检测枚举值
        if current_enum is not None:
            ev_match = RE_ENUM_VALUE.match(line)
            if ev_match:
                val_name = ev_match.group(1)
                val_value = ev_match.group(2)
                if val_name not in ("public", "private", "protected"):
                    current_enum["values"].append({
                        "name": val_name,
                        "value": val_value.strip() if val_value else None,
                    })
                    i += 1
                    continue
            # 枚举结束
            if line.strip().startswith("};") or line.strip() == "}":
                if current_class is not None:
                    current_class["enums"].append(current_enum)
                else:
                    result["enums"].append(current_enum)
                current_enum = None
                if current_class is not None:
                    i += 1
                    continue

        # 在类内部解析方法
        if current_class is not None:
            # 检测构造函数
            if re.match(rf'^\s*{re.escape(current_class["name"])}\s*\(', line):
                params_str = re.search(r'\((.*)\)', line)
                params = _parse_params(params_str.group(1)) if params_str else []
                ann = RE_ANNOTATION.findall(line)
                current_class.setdefault("constructors", []).append({
                    "parameters": params,
                    "annotations": ann,
                })
                i += 1
                continue

            # 检测方法
            method_match = RE_METHOD.match(line)
            if method_match:
                return_type = method_match.group(1).strip()
                method_name = method_match.group(2).strip()
                params_str = method_match.group(3).strip()
                is_const = method_match.group(4) is not None

                params = _parse_params(params_str)
                annotations = RE_ANNOTATION.findall(line)

                # 判断方法类型
                is_static = line.strip().startswith("static")
                is_virtual = line.strip().startswith("virtual")

                method_info = {
                    "name": method_name,
                    "return_type": return_type,
                    "parameters": params,
                    "is_const": is_const,
                    "is_static": is_static,
                    "is_virtual": is_virtual,
                    "annotations": annotations,
                    "needs_custom_code": return_type in SIP_PYTHON_TYPES,
                    "has_method_code": False,
                }

                if is_static:
                    current_class["static_methods"].append(method_info)
                else:
                    current_class["methods"].append(method_info)
                i += 1
                continue

            # 检测类的结束括号
            if line.strip().startswith("};"):
                result["classes"].append(current_class)
                current_class = None
                brace_depth = 0
                i += 1
                continue

        i += 1

    # 处理最后一个类（如果文件不以 }; 结束）
    if current_class is not None:
        result["classes"].append(current_class)

    return result


def _parse_params(params_str: str) -> List[dict]:
    """解析 SIP 方法参数字符串。"""
    if not params_str or params_str.strip() == "":
        return []

    params = []
    # 处理嵌套括号（模板参数 etc）
    depth = 0
    current_parts = []
    for c in params_str:
        if c in "<({":
            depth += 1
            current_parts.append(c)
        elif c in ">)}":
            depth -= 1
            current_parts.append(c)
        elif c == "," and depth == 0:
            params.append("".join(current_parts).strip())
            current_parts = []
        else:
            current_parts.append(c)

    if current_parts:
        params.append("".join(current_parts).strip())

    result = []
    for p in params:
        if not p:
            continue

        # 提取标注
        annotations = RE_ANNOTATION.findall(p)
        clean_p = RE_ANNOTATION.sub("", p).strip()

        # 分割类型和参数名
        parts = clean_p.rsplit(None, 1)
        if len(parts) == 2 and parts[1] not in ("*", "&", "const", "unsigned", "long", "char", "int", "float", "double"):
            param_type = parts[0]
            param_name = parts[1].rstrip("*&")
        elif len(parts) >= 1:
            param_type = clean_p
            param_name = ""
        else:
            continue

        result.append({
            "type": param_type.strip(),
            "name": param_name.strip(),
            "annotations": annotations,
        })

    return result


def parse_all_sip_files(sip_dir: str) -> dict:
    """解析 sip/ 目录下的所有 .sip 文件。"""
    result = {
        "files": [],
        "classes": {},
        "enums": [],
        "class_count": 0,
        "method_count": 0,
    }

    sip_dir_path = Path(sip_dir)
    if not sip_dir_path.is_dir():
        print(f"错误: SIP 目录不存在: {sip_dir}")
        return result

    sip_files = sorted(sip_dir_path.glob("*.sip"))
    print(f"发现 {len(sip_files)} 个 .sip 文件")

    for sf in sip_files:
        if sf.name == "fbx_module.sip":
            # 主模块文件单独处理
            continue

        try:
            parsed = parse_sip_file(str(sf))
            result["files"].append(parsed)

            for cls in parsed.get("classes", []):
                cls_name = cls["name"]
                if cls_name not in result["classes"]:
                    result["classes"][cls_name] = cls
                    result["class_count"] += 1
                result["method_count"] += len(cls.get("methods", [])) + len(cls.get("static_methods", []))

            for enum in parsed.get("enums", []):
                result["enums"].append(enum)

        except Exception as e:
            print(f"  [WARN] 解析 SIP 文件失败: {sf.name} — {e}", file=sys.stderr)

    return result


# ---------------------------------------------------------------------------
# 命令行入口
# ---------------------------------------------------------------------------

def main():
    parser = argparse.ArgumentParser(
        description="SIP 绑定解析器 — 从现有 .sip 文件提取绑定信息"
    )
    parser.add_argument(
        "--sip-dir", required=True,
        help="SIP 文件目录路径 (例如: sip/)"
    )
    parser.add_argument(
        "--output", "-o", default="build/existing_bindings.json",
        help="输出 JSON 文件路径 (默认: build/existing_bindings.json)"
    )
    parser.add_argument(
        "--summary", "-s", action="store_true",
        help="仅打印摘要信息"
    )
    args = parser.parse_args()

    print(f"SIP 目录: {args.sip_dir}")
    print(f"正在解析...")

    result = parse_all_sip_files(args.sip_dir)

    if args.summary:
        print(f"\n解析结果摘要:")
        print(f"  类数量:   {result['class_count']}")
        print(f"  方法数量: {result['method_count']}")
        print(f"  枚举数量: {len(result['enums'])}")
        print(f"  文件数量: {len(result['files'])}")

        # 列出前 10 个最小的文件（潜在不完整绑定）
        file_sizes = []
        for f in result["files"]:
            file_sizes.append((f["file"], len(f["classes"]),
                               sum(len(c.get("methods", [])) for c in f["classes"])))
        file_sizes.sort(key=lambda x: x[2])  # 按方法数排序
        print(f"\n方法数最少的 10 个文件（潜在不完整绑定）:")
        for fname, ncls, nmeth in file_sizes[:10]:
            print(f"  {fname:40s} {ncls:2d} 类, {nmeth:3d} 方法")
        return

    # 写入输出
    output_path = os.path.abspath(args.output)
    os.makedirs(os.path.dirname(output_path), exist_ok=True)

    with open(output_path, "w", encoding="utf-8") as f:
        json.dump(result, f, indent=2, ensure_ascii=False)

    print(f"\n解析完成!")
    print(f"  类数量:   {result['class_count']}")
    print(f"  方法数量: {result['method_count']}")
    print(f"  枚举数量: {len(result['enums'])}")
    print(f"  输出文件: {output_path}")


if __name__ == "__main__":
    main()
