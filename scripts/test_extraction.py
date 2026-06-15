#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""快速诊断 FBX SDK 解析问题的脚本。"""

import clang.cindex
from clang.cindex import CursorKind
import os

FBX_SDK = r"D:\_Code_Here\FbxPythonBindings\FBX SDK\2020.3.7"
INCLUDE = os.path.join(FBX_SDK, "include")
FBXSDK_INC = os.path.join(INCLUDE, "fbxsdk")

headers_to_test = [
    os.path.join(FBXSDK_INC, "scene/geometry/fbxmesh.h"),
    os.path.join(FBXSDK_INC, "core/fbxemitter.h"),
    os.path.join(FBXSDK_INC, "core/fbxstream.h"),
    os.path.join(FBXSDK_INC, "core/fbxmanager.h"),
    os.path.join(FBXSDK_INC, "core/fbxobject.h"),
]

COMMON_ARGS = [
    "-x", "c++",
    "-std=c++14",
    f"-I{INCLUDE}",
    f"-I{FBXSDK_INC}",
    "-D_WIN64",
    "-DFBXSDK_DLL",
    "-DNDEBUG",
    "-fms-extensions",
    "-fms-compatibility",
    "-Wno-ignored-attributes",
    "-Wno-unknown-attributes",
    "-Wno-microsoft-include",
]

index = clang.cindex.Index.create()

for header in headers_to_test:
    if not os.path.isfile(header):
        print(f"跳过 (不存在): {header}")
        continue

    rel = os.path.relpath(header, INCLUDE)
    print(f"\n=== {rel} ===")

    tu = index.parse(header, args=COMMON_ARGS)

    # 诊断信息
    errors = [d for d in tu.diagnostics
              if d.severity >= clang.cindex.Diagnostic.Error]
    fatals = [d for d in tu.diagnostics
              if d.severity >= clang.cindex.Diagnostic.Fatal]
    warnings = [d for d in tu.diagnostics
                if d.severity == clang.cindex.Diagnostic.Warning]

    print(f"  诊断: {len(errors)} 错误, {len(fatals)} 致命, {len(warnings)} 警告")

    if fatals:
        print(f"  致命错误 (前5个):")
        for d in fatals[:5]:
            print(f"    {d.spelling}")

    if errors:
        print(f"  错误 (前5个):")
        for d in errors[:5]:
            loc = d.location
            print(f"    {loc.file}:{loc.line}: {d.spelling}")

    # 统计类定义
    all_classes = []
    header_classes = []
    header_norm = os.path.normpath(header)

    for c in tu.cursor.walk_preorder():
        if c.kind == CursorKind.CLASS_DECL and c.is_definition():
            loc = c.location
            if loc.file:
                cursor_file_norm = os.path.normpath(str(loc.file.name))
                all_classes.append(c.spelling)
                if cursor_file_norm == header_norm:
                    header_classes.append((c.spelling, loc.line))

    print(f"  全部类定义: {len(all_classes)}")
    print(f"  本文件类定义: {len(header_classes)}")
    for name, line in header_classes[:15]:
        print(f"    - {name} (行 {line})")

# 测试通过 fbxsdk.h 宏包含
print(f"\n=== 通过 <fbxsdk.h> 解析 ===")
header = os.path.join(INCLUDE, "fbxsdk.h")
tu = index.parse(header, args=COMMON_ARGS)

errors = [d for d in tu.diagnostics
          if d.severity >= clang.cindex.Diagnostic.Error]
fatals = [d for d in tu.diagnostics
          if d.severity >= clang.cindex.Diagnostic.Fatal]

print(f"  诊断: {len(errors)} 错误, {len(fatals)} 致命")

all_classes = []
for c in tu.cursor.walk_preorder():
    if c.kind == CursorKind.CLASS_DECL and c.is_definition():
        all_classes.append(c.spelling)

print(f"  全部类定义: {len(all_classes)}")
# 只显示 Fbx 前缀的
fbx_classes = [c for c in all_classes if c.startswith("Fbx")]
print(f"  Fbx* 类: {len(fbx_classes)}")
for name in fbx_classes[:20]:
    print(f"    - {name}")
