#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""
PYI 类型存根解析器 — 从 SIP 生成的 .pyi 文件提取 API 信息

由于 Clang 头文件解析在 Windows 上可能遇到系统头文件缺失的问题，
此脚本提供后备方案：解析已生成的 fbx.pyi 类型存根文件。

.pyi 文件是 SIP 编译时生成的，包含所有已绑定类的类型签名。
通过对比 .pyi 与 .sip 文件，可以发现 .pyi 中有但 .sip 中没有的类/方法
（这些可能是 SIP 自动推断的类型，或需要在 .sip 中显式声明的）。

用法:
    python scripts/pyi_parser.py                         \
        --pyi build/fbx/fbx.pyi                            \
        --output build/pyi_api.json
"""

from __future__ import annotations

import argparse
import ast
import json
import os
import re
import sys
from typing import Any, Dict, List, Optional


def _safe_literal_eval(node) -> Any:
    """安全的 literal_eval，处理 Ellipsis 等非标准类型。"""
    try:
        val = ast.literal_eval(node)
        if val is Ellipsis or val is ...:
            return "..."
        return val
    except (ValueError, SyntaxError, TypeError):
        return None


def parse_pyi_file(filepath: str) -> dict:
    """解析 .pyi 类型存根文件。

    使用 Python 的 ast 模块解析 .pyi 文件（.pyi 语法是 Python 语法的子集）。
    """
    result = {
        "file": filepath,
        "classes": [],
        "functions": [],
        "enums": [],  # 从类属性收集
    }

    with open(filepath, "r", encoding="utf-8", errors="replace") as f:
        source = f.read()

    try:
        tree = ast.parse(source)
    except SyntaxError as e:
        print(f"  [WARN] .pyi 语法错误: {e}", file=sys.stderr)
        # 尝试逐行解析
        return _parse_pyi_fallback(source, filepath)

    for node in ast.iter_child_nodes(tree):
        if isinstance(node, ast.ClassDef):
            cls_info = _extract_class_from_ast(node)
            result["classes"].append(cls_info)
        elif isinstance(node, ast.FunctionDef):
            func_info = _extract_function_from_ast(node)
            result["functions"].append(func_info)
        elif isinstance(node, ast.Assign):
            # 模块级别的常量/枚举
            for target in node.targets:
                if isinstance(target, ast.Name):
                    result["enums"].append({
                        "name": target.id,
                        "value": _safe_literal_eval(node.value) if hasattr(node, 'value') else None,
                    })

    return result


def _extract_class_from_ast(node: ast.ClassDef) -> dict:
    """从 AST ClassDef 节点提取类信息。"""
    bases = []
    for base in node.bases:
        if isinstance(base, ast.Name):
            bases.append(base.id)
        elif isinstance(base, ast.Attribute):
            bases.append(f"{base.value.id}.{base.attr}" if isinstance(base.value, ast.Name) else base.attr)

    methods = []
    static_methods = []
    classmethods = []
    properties = []

    for child in ast.iter_child_nodes(node):
        if isinstance(child, ast.FunctionDef):
            func_info = _extract_function_from_ast(child)
            # 检查装饰器
            is_static = False
            is_classmethod = False
            is_property = False
            for decorator in child.decorator_list:
                if isinstance(decorator, ast.Name):
                    if decorator.id == "staticmethod":
                        is_static = True
                    elif decorator.id == "classmethod":
                        is_classmethod = True
                    elif decorator.id == "property":
                        is_property = True

            if is_property:
                properties.append(func_info)
            elif is_static:
                static_methods.append(func_info)
            elif is_classmethod:
                classmethods.append(func_info)
            else:
                methods.append(func_info)

    return {
        "name": node.name,
        "bases": bases,
        "methods": methods,
        "static_methods": static_methods,
        "classmethods": classmethods,
        "properties": properties,
        "line": node.lineno,
    }


def _extract_function_from_ast(node: ast.FunctionDef) -> dict:
    """从 AST FunctionDef 节点提取函数信息。"""
    # 参数
    params = []
    for arg in node.args.args:
        param_type = ""
        if arg.annotation:
            param_type = ast.unparse(arg.annotation) if hasattr(ast, 'unparse') else _ast_annotation_to_str(arg.annotation)
        params.append({
            "name": arg.arg,
            "type": param_type,
        })

    # 返回类型
    return_type = ""
    if node.returns:
        return_type = ast.unparse(node.returns) if hasattr(ast, 'unparse') else _ast_annotation_to_str(node.returns)

    return {
        "name": node.name,
        "return_type": return_type,
        "parameters": params,
    }


def _ast_annotation_to_str(node) -> str:
    """将 AST 注解节点转为字符串（用于 Python < 3.9，没有 ast.unparse）。"""
    if isinstance(node, ast.Name):
        return node.id
    elif isinstance(node, ast.Constant):
        return str(node.value)
    elif isinstance(node, ast.Attribute):
        return f"{_ast_annotation_to_str(node.value)}.{node.attr}"
    elif isinstance(node, ast.Subscript):
        return f"{_ast_annotation_to_str(node.value)}[{_ast_annotation_to_str(node.slice)}]"
    elif isinstance(node, ast.Index):  # Python < 3.9
        return _ast_annotation_to_str(node.value)
    elif isinstance(node, ast.Tuple):
        return ", ".join(_ast_annotation_to_str(e) for e in node.elts)
    elif isinstance(node, ast.BinOp):
        return "Any"
    return "Any"


def _parse_pyi_fallback(source: str, filepath: str) -> dict:
    """当 ast.parse 失败时的后备解析器（使用正则表达式）。"""
    result = {
        "file": filepath,
        "classes": [],
        "functions": [],
    }

    lines = source.split("\n")

    # 简单的正则解析（不如 AST 精确，但作为后备）
    RE_CLASS = re.compile(r'^class\s+(\w+)\s*(?:\(([^)]*)\))?\s*:')
    RE_METHOD = re.compile(r'^\s+def\s+(\w+)\s*\(([^)]*)\)\s*(?:->\s*(.+?))?\s*:')

    current_class = None
    for line in lines:
        class_match = RE_CLASS.match(line)
        if class_match:
            name = class_match.group(1)
            bases_str = class_match.group(2) or ""
            bases = [b.strip() for b in bases_str.split(",") if b.strip()]
            current_class = {"name": name, "bases": bases, "methods": []}
            result["classes"].append(current_class)
            continue

        if current_class is not None:
            method_match = RE_METHOD.match(line)
            if method_match:
                current_class["methods"].append({
                    "name": method_match.group(1),
                    "parameters": method_match.group(2),
                    "return_type": (method_match.group(3) or "").strip(),
                })
            elif line.strip() and not line.startswith("    "):
                current_class = None

    return result


# ---------------------------------------------------------------------------
# 命令行入口
# ---------------------------------------------------------------------------

def main():
    parser = argparse.ArgumentParser(
        description="PYI 类型存根解析器 — 从 .pyi 文件提取 API 信息"
    )
    parser.add_argument(
        "--pyi", required=True,
        help="fbx.pyi 类型存根文件路径"
    )
    parser.add_argument(
        "--output", "-o", default="build/pyi_api.json",
        help="输出 JSON 文件路径"
    )
    parser.add_argument(
        "--summary", "-s", action="store_true",
        help="仅打印摘要"
    )
    args = parser.parse_args()

    if not os.path.isfile(args.pyi):
        print(f"错误: .pyi 文件不存在: {args.pyi}")
        sys.exit(1)

    print(f".pyi 文件: {args.pyi}")
    result = parse_pyi_file(args.pyi)

    total_methods = sum(
        len(c.get("methods", [])) + len(c.get("static_methods", []))
        for c in result["classes"]
    )

    if args.summary:
        print(f"\n解析结果:")
        print(f"  类数量:   {len(result['classes'])}")
        print(f"  方法数量: {total_methods}")
        print(f"  全局函数: {len(result['functions'])}")

        # 方法数最多的 10 个类
        by_methods = sorted(
            result["classes"],
            key=lambda c: len(c.get("methods", [])) + len(c.get("static_methods", [])),
            reverse=True,
        )
        print(f"\n方法数最多的 10 个类:")
        for c in by_methods[:10]:
            n = len(c.get("methods", [])) + len(c.get("static_methods", []))
            print(f"  {c['name']}: {n} 方法")
        return

    os.makedirs(os.path.dirname(os.path.abspath(args.output)), exist_ok=True)
    with open(args.output, "w", encoding="utf-8") as f:
        json.dump(result, f, indent=2, ensure_ascii=False)

    print(f"\n解析完成!")
    print(f"  类数量:   {len(result['classes'])}")
    print(f"  方法数量: {total_methods}")
    print(f"  输出文件: {args.output}")


if __name__ == "__main__":
    main()
