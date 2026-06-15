#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""
FBX SDK 批量 API 提取器 — 通过解析 fbxsdk.h (伞形头文件) 一次性提取所有类。

与 extract_fbx_api.py 的不同之处：
- 使用单个翻译单元 (fbxsdk.h) 而不是 199 个独立文件
- 不需要基于文件的类归属过滤
- 一次性获取所有可达的类定义

用法:
    python scripts/extract_fbx_bulk.py                         \
        --fbx-sdk "D:/_Code_Here/FbxPythonBindings/FBX SDK/2020.3.7"  \
        --output build/api_database_bulk.json
"""

from __future__ import annotations

import argparse
import json
import os
import sys
from datetime import datetime
from typing import Any, Dict, List, Optional

# 添加父目录到 path
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from extract_fbx_api import (
    _safe_cursor_bool,
    _find_windows_sdk_include,
    _find_stubs_dir,
    _configure_libclang,
    FbxApiExtractor,
)

try:
    import clang.cindex
    from clang.cindex import CursorKind, AccessSpecifier
except ImportError:
    print("错误: 需要安装 libclang。")
    sys.exit(1)


class BulkFbxExtractor:
    """通过单个翻译单元批量提取所有 FBX SDK 类。"""

    def __init__(self, fbx_sdk_root: str, verbose: bool = False):
        self.fbx_sdk_root = fbx_sdk_root
        self.include_dir = os.path.join(fbx_sdk_root, "include")
        self.verbose = verbose
        self.classes: Dict[str, dict] = {}
        self.enums: Dict[str, dict] = {}
        self.functions: List[dict] = []

        # 配置 LLVM libclang
        if _configure_libclang():
            self._log("已配置 LLVM libclang.dll")

        self.index = clang.cindex.Index.create()
        self.system_includes = _find_windows_sdk_include()

    def _log(self, msg: str):
        if self.verbose:
            print(f"  [INFO] {msg}", file=sys.stderr)

    def get_compile_args(self) -> List[str]:
        args = [
            "-x", "c++",
            "-std=c++14",
            "-nostdinc++",
            "-D_WIN64", "-D_WINDOWS", "-DNDEBUG",
            "-DFBXSDK_DLL", "-DFBXSDK_SHARED",
            f"-I{self.include_dir}",
            f"-I{os.path.join(self.include_dir, 'fbxsdk')}",
            "-fms-extensions", "-fms-compatibility",
            "-fdelayed-template-parsing",
            "-Wno-ignored-attributes",
            "-Wno-unknown-attributes",
            "-Wno-microsoft-include",
            "-Wno-microsoft-exception-spec",
            "-Wno-pragma-pack",
        ]
        for inc in self.system_includes:
            args.append(f"-isystem{inc}")
        return args

    def extract_all(self) -> dict:
        umbrella = os.path.join(self.include_dir, "fbxsdk.h")
        if not os.path.isfile(umbrella):
            print(f"错误: 未找到 fbxsdk.h: {umbrella}")
            sys.exit(1)

        self._log(f"正在解析伞形头文件: fbxsdk.h")
        args = self.get_compile_args()
        self._log(f"编译参数: {args}")

        tu = self.index.parse(umbrella, args=args)

        # 诊断信息
        errors = [d for d in tu.diagnostics if d.severity >= clang.cindex.Diagnostic.Error]
        fatals = [d for d in tu.diagnostics if d.severity >= clang.cindex.Diagnostic.Fatal]
        self._log(f"解析诊断: {len(errors)} 错误, {len(fatals)} 致命")

        if errors:
            self._log("前 10 个错误:")
            for d in errors[:10]:
                self._log(f"  {d.location.file}:{d.location.line}: {d.spelling}")

        # 遍历 AST
        self._walk_cursor(tu.cursor)
        return self._build_result()

    def _walk_cursor(self, cursor, depth: int = 0):
        if depth > 12:
            return

        kind = cursor.kind

        if kind == CursorKind.CLASS_DECL or kind == CursorKind.STRUCT_DECL:
            if cursor.is_definition():
                class_name = cursor.spelling
                if class_name and "(anonymous" not in class_name and not class_name.startswith("_"):
                    full_name = self._get_fully_qualified_name(cursor)
                    if full_name not in self.classes:
                        self._extract_class(cursor, kind)

        elif kind == CursorKind.ENUM_DECL:
            name = cursor.spelling
            if name and "(anonymous" not in name:
                self._extract_enum(cursor)

        elif kind == CursorKind.FUNCTION_DECL:
            self._extract_free_function(cursor)

        for child in cursor.get_children():
            self._walk_cursor(child, depth + 1)

    def _get_fully_qualified_name(self, cursor) -> str:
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

    def _extract_class(self, cursor, decl_kind):
        class_name = cursor.spelling
        full_name = self._get_fully_qualified_name(cursor)

        bases = []
        is_abstract = False
        methods = []
        static_methods = []
        enums = []
        constants = []
        in_internal = False

        for child in cursor.get_children():
            if child.kind == CursorKind.CXX_BASE_SPECIFIER:
                base_type = child.type.spelling
                bases.append({"name": base_type, "access": "public"})

            elif child.kind == CursorKind.UNEXPOSED_DECL:
                tokens = " ".join([t.spelling for t in child.get_tokens()])
                if "WARNING" in tokens and "internal use" in tokens:
                    in_internal = True
                elif "%End" in tokens:
                    in_internal = False

            elif child.kind in (CursorKind.CXX_METHOD, CursorKind.CONSTRUCTOR,
                                CursorKind.DESTRUCTOR):
                if not in_internal and child.access_specifier == AccessSpecifier.PUBLIC:
                    mi = self._extract_method(child)
                    if mi:
                        if mi.get("is_pure_virtual"):
                            is_abstract = True
                        if mi.get("is_static"):
                            static_methods.append(mi)
                        else:
                            methods.append(mi)

            elif child.kind == CursorKind.ENUM_DECL:
                if not in_internal:
                    ei = self._extract_enum(child)
                    if ei:
                        enums.append(ei)

            elif child.kind == CursorKind.VAR_DECL:
                if not in_internal:
                    fi = self._extract_field(child)
                    if fi and fi.get("is_static") and fi.get("access") == "public":
                        constants.append(fi)

        class_info = {
            "name": class_name,
            "full_name": full_name,
            "is_struct": (decl_kind == CursorKind.STRUCT_DECL),
            "is_abstract": is_abstract,
            "bases": bases,
            "methods": methods,
            "static_methods": static_methods,
            "enums": enums,
            "constants": constants,
            "header": "fbxsdk.h (umbrella)",
            "line": cursor.location.line,
        }

        self.classes[full_name] = class_info

        # Also index by short name for easier lookup
        if class_name not in self.classes:
            self.classes[class_name] = class_info

    def _extract_method(self, cursor):
        name = cursor.spelling
        if not name or name.startswith("__"):
            return None

        kind = cursor.kind
        is_ctor = (kind == CursorKind.CONSTRUCTOR)
        is_dtor = (kind == CursorKind.DESTRUCTOR)

        return_type = cursor.result_type.spelling if not (is_ctor or is_dtor) else ""
        if return_type.endswith("= 0"):
            return_type = return_type[:-3].strip()

        params = []
        for child in cursor.get_children():
            if child.kind == CursorKind.PARM_DECL:
                params.append({
                    "name": child.spelling or "arg",
                    "type": child.type.spelling,
                })

        return {
            "name": name,
            "is_constructor": is_ctor,
            "is_destructor": is_dtor,
            "is_static": _safe_cursor_bool(cursor, 'is_static_method'),
            "is_virtual": _safe_cursor_bool(cursor, 'is_virtual_method'),
            "is_pure_virtual": _safe_cursor_bool(cursor, 'is_pure_virtual_method'),
            "is_const": _safe_cursor_bool(cursor, 'is_const_method'),
            "return_type": return_type,
            "parameters": params,
            "access": "public",
            "line": cursor.location.line,
        }

    def _extract_enum(self, cursor):
        name = cursor.spelling or "(anonymous)"
        values = []
        for child in cursor.get_children():
            if child.kind == CursorKind.ENUM_CONSTANT_DECL:
                values.append({
                    "name": child.spelling,
                    "value": child.enum_value,
                })
        if not values:
            return None
        return {"name": name, "values": values}

    def _extract_field(self, cursor):
        name = cursor.spelling
        if not name:
            return None
        return {
            "name": name,
            "type": cursor.type.spelling,
            "is_static": _safe_cursor_bool(cursor, 'is_static'),
            "access": "public",
        }

    def _extract_free_function(self, cursor):
        name = cursor.spelling
        if not name:
            return
        params = []
        for child in cursor.get_children():
            if child.kind == CursorKind.PARM_DECL:
                params.append({
                    "name": child.spelling or "arg",
                    "type": child.type.spelling,
                })
        self.functions.append({
            "name": name,
            "return_type": cursor.result_type.spelling,
            "parameters": params,
        })

    def _build_result(self):
        total_methods = sum(
            len(c.get("methods", [])) + len(c.get("static_methods", []))
            for c in self.classes.values() if "full_name" in c
        )
        return {
            "metadata": {
                "fbx_sdk_root": self.fbx_sdk_root,
                "total_classes": len([c for c in self.classes.values() if "full_name" in c]),
                "total_methods": total_methods,
                "total_enums": len(self.enums),
                "total_free_functions": len(self.functions),
                "extraction_timestamp": datetime.now().isoformat(),
                "mode": "bulk (umbrella header)",
            },
            "classes": {k: v for k, v in self.classes.items() if "full_name" in v},
            "free_enums": self.enums,
            "free_functions": self.functions,
        }


def main():
    parser = argparse.ArgumentParser(description="FBX SDK 批量 API 提取器")
    parser.add_argument("--fbx-sdk", required=True, help="FBX SDK 根目录")
    parser.add_argument("--output", "-o", default="build/api_database_bulk.json")
    parser.add_argument("--verbose", "-v", action="store_true")
    args = parser.parse_args()

    extractor = BulkFbxExtractor(args.fbx_sdk, verbose=args.verbose)
    result = extractor.extract_all()
    result["metadata"]["extraction_timestamp"] = datetime.now().isoformat()

    os.makedirs(os.path.dirname(os.path.abspath(args.output)), exist_ok=True)
    with open(args.output, "w", encoding="utf-8") as f:
        json.dump(result, f, indent=2, ensure_ascii=False)

    meta = result["metadata"]
    print(f"\n批量提取完成!")
    print(f"  类数量:     {meta['total_classes']}")
    print(f"  方法数量:   {meta['total_methods']}")
    print(f"  枚举数量:   {meta['total_enums']}")
    print(f"  全局函数:   {meta['total_free_functions']}")
    print(f"  输出文件:   {args.output}")


if __name__ == "__main__":
    main()
