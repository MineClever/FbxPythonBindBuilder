#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""
FBX SDK API Extractor — 阶段 1：API 数据库构建

使用 libclang Python bindings 解析 FBX SDK C++ 头文件的 AST，
提取所有公共类、方法、枚举和继承关系，输出为结构化 JSON。

用法:
    python scripts/extract_fbx_api.py                          \
        --fbx-sdk "D:/_Code_Here/FbxPythonBindings/FBX SDK/2020.3.7"  \
        --output build/api_database.json

依赖:
    pip install libclang
"""

from __future__ import annotations

import argparse
import json
import os
import sys
from pathlib import Path
from typing import Any, Dict, List, Optional, Set, Tuple

try:
    import clang.cindex
    from clang.cindex import CursorKind, TypeKind, AccessSpecifier
except ImportError:
    print("错误: 需要安装 libclang。请运行: pip install libclang")
    print("此外需要系统安装 LLVM/clang。Windows 用户请安装 LLVM 并设置 LIBCLANG_PATH 环境变量。")
    sys.exit(1)


# ---------------------------------------------------------------------------
# 类型映射辅助
# ---------------------------------------------------------------------------

# 需要跳过的 FBX SDK 内部头文件模式
SKIP_HEADER_PATTERNS = [
    "fbxsdk_def.h",
    "fbxsdk_nsbegin.h",
    "fbxsdk_nsend.h",
    "fbxsdk_version.h",
    "/arch/",        # 平台抽象层（fbxalloc, fbxarch, fbxnew, fbxstdcompliant）
    "/sync/",        # 线程同步（fbxatomic, fbxclock, fbxsync, fbxthread）
    "/base/",        # 内部数据结构（fbxbitset, fbxcharptrset, fbxcontainerallocators 等）
]

# 标记为"内部使用"的 DOXYGEN 跳过区域
INTERNAL_MARKER = "WARNING! Anything beyond these lines is for internal use"

# C++ 基础类型 → SIP 类型映射
CPP_TO_SIP_TYPE = {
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
    "const char*": "const char*",
    "char*": "char*",
    "void*": "void*",
    "": "",
}


def should_skip_header(filepath: str) -> bool:
    """判断是否应跳过该头文件（内部实现 / 平台抽象 / 线程同步等）。"""
    filepath_lower = filepath.replace("\\", "/").lower()
    for pattern in SKIP_HEADER_PATTERNS:
        if pattern.lower() in filepath_lower:
            return True
    return False


def get_public_headers(fbx_sdk_root: str) -> List[str]:
    """收集所有应分析的 FBX SDK 公共头文件。"""
    include_dir = os.path.join(fbx_sdk_root, "include", "fbxsdk")
    headers = []
    for root, dirs, files in os.walk(include_dir):
        for f in files:
            if f.endswith(".h"):
                full_path = os.path.join(root, f)
                if not should_skip_header(full_path):
                    headers.append(full_path)
    return sorted(headers)


def normalize_type_name(type_name: str) -> str:
    """清理类型名称中的多余空格和修饰符。"""
    name = type_name.strip()
    # 去除多余的 const 修饰
    while name.startswith("const "):
        name = name[6:]
    # 压缩多余空格
    name = " ".join(name.split())
    return name


def get_cursor_kind_name(kind: CursorKind) -> str:
    """返回可读的光标类型名称。"""
    try:
        return str(kind).split(".")[-1]
    except Exception:
        return str(kind)


def _safe_cursor_bool(cursor, attr_name: str) -> bool:
    """安全地获取 Cursor 的布尔属性（兼容不同版本的 libclang）。"""
    try:
        method = getattr(cursor, attr_name, None)
        if callable(method):
            return bool(method())
        return False
    except Exception:
        return False


# ---------------------------------------------------------------------------
# AST 提取核心
# ---------------------------------------------------------------------------

def _find_llvm_libclang() -> Optional[str]:
    """检测 LLVM 安装目录中的 libclang.dll。"""
    llvm_paths = [
        r"H:\Program Files\LLVM\bin\libclang.dll",
        r"C:\Program Files\LLVM\bin\libclang.dll",
    ]
    for p in llvm_paths:
        if os.path.isfile(p):
            return p
    return None


def _find_stubs_dir() -> Optional[str]:
    """查找存根头文件目录 (scripts/stubs/)。"""
    # 相对于 extract_fbx_api.py 的位置
    script_dir = os.path.dirname(os.path.abspath(__file__))
    stubs = os.path.join(script_dir, "stubs")
    if os.path.isdir(stubs):
        return stubs
    return None


def _find_windows_sdk_include(extra_msvc_include: Optional[str] = None) -> List[str]:
    """自动检测 Windows SDK 和 MSVC 包含路径。"""
    result = []

    # 如果手动指定了 MSVC include 路径，优先使用
    if extra_msvc_include and os.path.isdir(extra_msvc_include):
        result.append(extra_msvc_include)

    # MSVC C++ 头文件 (new, type_traits, string, vcruntime, 等) — 最高优先级
    msvc_bases = [
        r"H:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC",
        r"H:\Program Files\Microsoft Visual Studio\2022\BuildTools\VC\Tools\MSVC",
        r"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC",
        r"C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Tools\MSVC",
        r"C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Tools\MSVC",
        r"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Tools\MSVC",
    ]
    for base in msvc_bases:
        if os.path.isdir(base):
            versions = sorted(os.listdir(base), reverse=True)
            for v in versions:
                inc = os.path.join(base, v, "include")
                if os.path.isdir(inc):
                    result.append(inc)
                    break
            break  # 只使用找到的第一个 MSVC 路径

    # 存根头文件 (作为后备，补充 MSVC 可能缺失的头文件)
    stubs_dir = _find_stubs_dir()
    if stubs_dir:
        result.append(stubs_dir)

    # Windows SDK (包含 ucrt, um, shared)
    winsdk_base = r"C:\Program Files (x86)\Windows Kits\10\Include"
    if os.path.isdir(winsdk_base):
        versions = sorted(
            [d for d in os.listdir(winsdk_base)
             if os.path.isdir(os.path.join(winsdk_base, d)) and d.startswith("10.")],
            reverse=True,
        )
        if versions:
            sdk_root = os.path.join(winsdk_base, versions[0])
            for sub in ["ucrt", "um", "shared"]:
                p = os.path.join(sdk_root, sub)
                if os.path.isdir(p):
                    result.append(p)

    return result


def _configure_libclang() -> bool:
    """尝试使用 LLVM 的 libclang.dll (如果可用)。"""
    llvm_dll = _find_llvm_libclang()
    if llvm_dll:
        try:
            clang.cindex.Config.set_library_file(llvm_dll)
            return True
        except Exception:
            pass
    return False


class FbxApiExtractor:
    """从 FBX SDK 头文件中提取 API 信息。"""

    def __init__(self, fbx_sdk_root: str, verbose: bool = False,
                 extra_msvc_include: Optional[str] = None):
        self.fbx_sdk_root = fbx_sdk_root
        self.include_dir = os.path.join(fbx_sdk_root, "include")
        self.fbxsdk_include = os.path.join(self.include_dir, "fbxsdk")
        self.verbose = verbose

        # 尝试使用 LLVM 的 libclang.dll
        if _configure_libclang():
            self.log("已配置 LLVM libclang.dll")

        self.index = clang.cindex.Index.create()

        # 检测系统包含路径（包含存根目录）
        self.system_includes = _find_windows_sdk_include(extra_msvc_include)
        if verbose:
            print(f"  [INFO] 系统包含路径: {self.system_includes}")

        # 提取结果
        self.classes: Dict[str, dict] = {}
        self.enums: Dict[str, dict] = {}
        self.functions: List[dict] = []

    def log(self, msg: str):
        if self.verbose:
            print(f"  [INFO] {msg}", file=sys.stderr)

    def get_compile_args(self) -> List[str]:
        """构建 clang 编译参数。"""
        args = [
            "-x", "c++",
            "-std=c++14",
            # 预处理器定义
            "-D_WIN64",
            "-D_WINDOWS",
            "-DNDEBUG",
            # 注意: 不定义 FBXSDK_DLL — Clang 的 -DFOO 将宏展开为 1，
            # 这会导致 fbxtypes.h 中 "class FBXSDK_DLL FbxVectorTemplate" 变为
            # "class 1 FbxVectorTemplate" 而产生语法错误。
            # 头文件内部的 #define FBXSDK_DLL 会自动处理正确的定义。
            # FBX SDK 包含路径
            f"-I{self.include_dir}",
            f"-I{self.fbxsdk_include}",
            # MSVC 兼容模式
            "-fms-extensions",
            "-fms-compatibility",
            "-fdelayed-template-parsing",
            # 忽略常见警告
            "-Wno-ignored-attributes",
            "-Wno-unknown-attributes",
            "-Wno-microsoft-include",
            "-Wno-microsoft-exception-spec",
            "-Wno-pragma-pack",
            "-Wno-deprecated-declarations",
        ]
        # 添加系统包含路径 (stubs, UCRT, Windows SDK)
        for inc in self.system_includes:
            args.append(f"-isystem{inc}")
        return args

    def extract_all(self) -> dict:
        """提取所有公共头文件中的 API。"""
        headers = get_public_headers(self.fbx_sdk_root)
        self.log(f"发现 {len(headers)} 个待分析头文件")

        # 逐个解析头文件
        for i, header in enumerate(headers):
            rel_path = os.path.relpath(header, self.include_dir)
            self.log(f"[{i+1}/{len(headers)}] 正在解析: {rel_path}")
            try:
                self._extract_header(header)
            except Exception as e:
                self.log(f"  [WARN] 解析失败: {rel_path} — {e}")

        return self._build_result()

    def _extract_header(self, header_path: str):
        """解析单个头文件。"""
        args = self.get_compile_args()
        tu = self.index.parse(header_path, args=args)

        # 检查解析错误
        num_diagnostics = sum(1 for d in tu.diagnostics if d.severity >= clang.cindex.Diagnostic.Error)
        if num_diagnostics > 10:
            rel = os.path.relpath(header_path, self.include_dir)
            self.log(f"  [WARN] {rel}: {num_diagnostics} 个解析错误")

        # 遍历 AST
        self._visit_cursor(tu.cursor, header_path)

    def _visit_cursor(self, cursor, header_path: str, depth: int = 0):
        """递归遍历 AST 节点。"""
        # 避免过深递归
        if depth > 8:
            return

        kind = cursor.kind

        # 类/结构体定义
        if kind == CursorKind.CLASS_DECL or kind == CursorKind.STRUCT_DECL:
            # 只处理在本文件中有定义的类（非前向声明）
            if cursor.is_definition() and cursor.location.file:
                cursor_file = cursor.location.file.name
                if os.path.normpath(cursor_file) == os.path.normpath(header_path):
                    self._extract_class(cursor, header_path, kind)

        # 枚举定义
        elif kind == CursorKind.ENUM_DECL:
            if cursor.location.file:
                cursor_file = cursor.location.file.name
                if os.path.normpath(cursor_file) == os.path.normpath(header_path):
                    self._extract_enum(cursor, header_path)

        # 全局函数
        elif kind == CursorKind.FUNCTION_DECL:
            if cursor.location.file:
                cursor_file = cursor.location.file.name
                if os.path.normpath(cursor_file) == os.path.normpath(header_path):
                    self._extract_free_function(cursor, header_path)

        # 继续遍历子节点
        for child in cursor.get_children():
            self._visit_cursor(child, header_path, depth + 1)

    def _extract_class(self, cursor, header_path: str, decl_kind):
        """提取类/结构体信息。"""
        class_name = cursor.spelling
        if not class_name or class_name.startswith("_"):
            return

        # 跳过匿名类型
        if "(anonymous" in class_name:
            return

        full_name = self._get_fully_qualified_name(cursor)

        # 避免重复
        if full_name in self.classes:
            return

        # 基类
        bases = []
        for child in cursor.get_children():
            if child.kind == CursorKind.CXX_BASE_SPECIFIER:
                base_type = child.type.spelling
                access = "public"
                if child.access_specifier == AccessSpecifier.PROTECTED:
                    access = "protected"
                elif child.access_specifier == AccessSpecifier.PRIVATE:
                    access = "private"
                bases.append({
                    "name": normalize_type_name(base_type),
                    "access": access,
                })

        # 确定是否为 abstract（有纯虚方法）
        is_abstract = False
        methods = []
        static_methods = []
        enums = []
        constants = []
        fields = []

        # 标记是否在 DOXYGEN_SHOULD_SKIP_THIS 区域内
        in_internal_section = False

        for child in cursor.get_children():
            # 检查 DOXYGEN 内部区域标记
            if child.kind == CursorKind.UNEXPOSED_DECL:
                tokens = [t.spelling for t in child.get_tokens()]
                token_text = " ".join(tokens)
                if INTERNAL_MARKER in token_text:
                    in_internal_section = True
                    continue

            # 跳过内部区域的内容
            if in_internal_section:
                continue

            access = child.access_specifier

            # 方法
            if child.kind in (CursorKind.CXX_METHOD, CursorKind.CONSTRUCTOR, CursorKind.DESTRUCTOR):
                method_info = self._extract_method(child)
                if method_info:
                    if method_info.get("is_static"):
                        static_methods.append(method_info)
                    else:
                        if method_info.get("is_pure_virtual"):
                            is_abstract = True
                        methods.append(method_info)

            # 枚举（类内）
            elif child.kind == CursorKind.ENUM_DECL:
                enum_info = self._extract_enum(child, header_path)
                if enum_info:
                    enums.append(enum_info)

            # 静态常量
            elif child.kind == CursorKind.VAR_DECL:
                field_info = self._extract_field(child)
                if field_info and field_info.get("is_static"):
                    constants.append(field_info)

            # 字段
            elif child.kind == CursorKind.FIELD_DECL:
                field_info = self._extract_field(child)
                if field_info:
                    fields.append(field_info)

        # 确定是否为 struct
        is_struct = (decl_kind == CursorKind.STRUCT_DECL)

        class_info = {
            "name": class_name,
            "full_name": full_name,
            "is_struct": is_struct,
            "is_abstract": is_abstract,
            "bases": bases,
            "methods": methods,
            "static_methods": static_methods,
            "enums": enums,
            "constants": constants,
            "fields": fields,
            "header": os.path.relpath(header_path, self.include_dir),
            "file": os.path.relpath(cursor.location.file.name if cursor.location.file else "",
                                    self.include_dir),
            "line": cursor.location.line,
        }

        self.classes[full_name] = class_info

    def _extract_method(self, cursor) -> Optional[dict]:
        """提取方法签名信息。"""
        name = cursor.spelling

        # 跳过编译器生成的特殊方法
        if name.startswith("__"):
            return None
        if not name:
            return None

        kind = cursor.kind
        is_constructor = (kind == CursorKind.CONSTRUCTOR)
        is_destructor = (kind == CursorKind.DESTRUCTOR)

        # 返回类型
        if is_constructor or is_destructor:
            return_type = ""
        else:
            return_type = normalize_type_name(cursor.result_type.spelling)

        # 参数列表
        params = []
        for child in cursor.get_children():
            if child.kind == CursorKind.PARM_DECL:
                param_type = normalize_type_name(child.type.spelling)
                param_name = child.spelling
                params.append({
                    "name": param_name if param_name else f"arg",
                    "type": param_type,
                })

        # 访问修饰符
        access = "public"
        if cursor.access_specifier == AccessSpecifier.PROTECTED:
            access = "protected"
        elif cursor.access_specifier == AccessSpecifier.PRIVATE:
            access = "private"

        # 跳过非公开方法
        if access != "public":
            return None

        # 判断是否为纯虚方法 / 静态 / 虚 / const
        # libclang Python bindings 的 API 在不同版本间有差异
        is_pure_virtual = _safe_cursor_bool(cursor, 'is_pure_virtual_method')
        is_static = _safe_cursor_bool(cursor, 'is_static_method')
        is_virtual = _safe_cursor_bool(cursor, 'is_virtual_method')
        is_const = _safe_cursor_bool(cursor, 'is_const_method')

        # 如果没有 is_pure_virtual_method，检查 result_type 是否有 "= 0"
        if not is_pure_virtual and return_type.endswith("= 0"):
            is_pure_virtual = True
            return_type = return_type[:-3].strip()

        return {
            "name": name,
            "is_constructor": is_constructor,
            "is_destructor": is_destructor,
            "is_static": is_static,
            "is_virtual": is_virtual,
            "is_pure_virtual": is_pure_virtual,
            "is_const": is_const,
            "return_type": return_type,
            "parameters": params,
            "access": access,
            "line": cursor.location.line,
        }

    def _extract_enum(self, cursor, header_path: str) -> Optional[dict]:
        """提取枚举信息。"""
        name = cursor.spelling
        if not name:
            # 匿名枚举
            name = "(anonymous)"

        values = []
        for child in cursor.get_children():
            if child.kind == CursorKind.ENUM_CONSTANT_DECL:
                values.append({
                    "name": child.spelling,
                    "value": child.enum_value,
                })

        if not values:
            return None

        return {
            "name": name,
            "values": values,
            "header": os.path.relpath(header_path, self.include_dir),
        }

    def _extract_field(self, cursor) -> Optional[dict]:
        """提取字段信息。"""
        name = cursor.spelling
        if not name:
            return None

        field_type = normalize_type_name(cursor.type.spelling)
        access = "public"
        if cursor.access_specifier == AccessSpecifier.PROTECTED:
            access = "protected"
        elif cursor.access_specifier == AccessSpecifier.PRIVATE:
            access = "private"

        return {
            "name": name,
            "type": field_type,
            "is_static": _safe_cursor_bool(cursor, 'is_static'),
            "is_const": _safe_cursor_bool(cursor.type, 'is_const_qualified'),
            "access": access,
        }

    def _extract_free_function(self, cursor, header_path: str):
        """提取全局函数。"""
        name = cursor.spelling
        if not name:
            return

        return_type = normalize_type_name(cursor.result_type.spelling)
        params = []
        for child in cursor.get_children():
            if child.kind == CursorKind.PARM_DECL:
                param_type = normalize_type_name(child.type.spelling)
                param_name = child.spelling
                params.append({
                    "name": param_name if param_name else "arg",
                    "type": param_type,
                })

        self.functions.append({
            "name": name,
            "return_type": return_type,
            "parameters": params,
            "header": os.path.relpath(header_path, self.include_dir),
            "file": os.path.relpath(cursor.location.file.name if cursor.location.file else "",
                                    self.include_dir),
            "line": cursor.location.line,
        })

    def _get_fully_qualified_name(self, cursor) -> str:
        """获取类的完全限定名（包含命名空间）。"""
        parts = []
        parent = cursor.semantic_parent
        while parent and parent.kind != CursorKind.TRANSLATION_UNIT:
            if parent.kind in (CursorKind.CLASS_DECL, CursorKind.STRUCT_DECL,
                               CursorKind.NAMESPACE):
                parts.append(parent.spelling)
            parent = parent.semantic_parent
        parts.reverse()
        parts.append(cursor.spelling)
        return "::".join(parts)

    def _build_result(self) -> dict:
        """构建最终输出的 API 数据库。"""
        # 统计信息
        total_methods = sum(
            len(c.get("methods", [])) + len(c.get("static_methods", []))
            for c in self.classes.values()
        )
        total_enums = sum(
            len(c.get("enums", [])) for c in self.classes.values()
        ) + len(self.enums)

        return {
            "metadata": {
                "fbx_sdk_root": self.fbx_sdk_root,
                "total_classes": len(self.classes),
                "total_methods": total_methods,
                "total_enums": total_enums,
                "total_free_functions": len(self.functions),
                "extraction_timestamp": "",  # 运行时会填充
            },
            "classes": self.classes,
            "free_enums": self.enums,
            "free_functions": self.functions,
        }


# ---------------------------------------------------------------------------
# 命令行入口
# ---------------------------------------------------------------------------

def main():
    parser = argparse.ArgumentParser(
        description="FBX SDK API Extractor — 从 C++ 头文件提取 API 信息"
    )
    parser.add_argument(
        "--fbx-sdk", required=True,
        help="FBX SDK 根目录路径 (包含 include/ 子目录)"
    )
    parser.add_argument(
        "--output", "-o", default="build/api_database.json",
        help="输出 JSON 文件路径 (默认: build/api_database.json)"
    )
    parser.add_argument(
        "--verbose", "-v", action="store_true",
        help="显示详细进度信息"
    )
    parser.add_argument(
        "--msvc-include",
        help="手动指定 MSVC C++ 头文件路径 (例如: C:/.../MSVC/14.44.35207/include)"
    )
    parser.add_argument(
        "--headers-only", action="store_true",
        help="仅列出待分析的头文件，不执行提取"
    )
    args = parser.parse_args()

    # 验证 FBX SDK 路径
    include_dir = os.path.join(args.fbx_sdk, "include", "fbxsdk")
    if not os.path.isdir(include_dir):
        print(f"错误: 未找到 FBX SDK include 目录: {include_dir}")
        sys.exit(1)

    if args.headers_only:
        headers = get_public_headers(args.fbx_sdk)
        print(f"共 {len(headers)} 个待分析头文件:")
        for h in headers:
            print(f"  {os.path.relpath(h, args.fbx_sdk)}")
        return

    # 执行提取
    print(f"FBX SDK: {args.fbx_sdk}")
    print(f"输出: {args.output}")
    print(f"正在分析头文件...")

    extractor = FbxApiExtractor(args.fbx_sdk, verbose=args.verbose,
                                extra_msvc_include=args.msvc_include)
    from datetime import datetime
    result = extractor.extract_all()
    result["metadata"]["extraction_timestamp"] = datetime.now().isoformat()

    # 写入输出
    output_path = os.path.abspath(args.output)
    os.makedirs(os.path.dirname(output_path), exist_ok=True)

    with open(output_path, "w", encoding="utf-8") as f:
        json.dump(result, f, indent=2, ensure_ascii=False)

    meta = result["metadata"]
    print(f"\n提取完成!")
    print(f"  类数量:     {meta['total_classes']}")
    print(f"  方法数量:   {meta['total_methods']}")
    print(f"  枚举数量:   {meta['total_enums']}")
    print(f"  全局函数:   {meta['total_free_functions']}")
    print(f"  输出文件:   {output_path}")


if __name__ == "__main__":
    main()
