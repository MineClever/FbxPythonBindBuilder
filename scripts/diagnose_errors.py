#!/usr/bin/env python
"""诊断 FBX SDK 头文件解析错误。"""

import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from extract_fbx_api import (
    _configure_libclang, _find_windows_sdk_include,
)
import clang.cindex
from clang.cindex import CursorKind

_configure_libclang()

FBX_SDK = r"D:\_Code_Here\FbxPythonBindings\FBX SDK\2020.3.7"
INCLUDE = os.path.join(FBX_SDK, "include")
FBXSDK_INC = os.path.join(INCLUDE, "fbxsdk")
SYSTEM_INCLUDES = _find_windows_sdk_include()

# Test a key header
HEADER = os.path.join(FBXSDK_INC, "scene/geometry/fbxmesh.h")

args = [
    "-x", "c++", "-std=c++14",
    "-D_WIN64", "-D_WINDOWS", "-DNDEBUG",
    "-DFBXSDK_DLL", "-DFBXSDK_SHARED",
    f"-I{INCLUDE}", f"-I{FBXSDK_INC}",
    "-fms-extensions", "-fms-compatibility",
    "-fdelayed-template-parsing",
    "-Wno-ignored-attributes", "-Wno-unknown-attributes",
    "-Wno-microsoft-include",
]
for inc in SYSTEM_INCLUDES:
    args.append(f"-isystem{inc}")

print(f"System includes: {SYSTEM_INCLUDES}")
print(f"\nParsing: {HEADER}")

index = clang.cindex.Index.create()
tu = index.parse(HEADER, args=args)

errors = [d for d in tu.diagnostics if d.severity >= clang.cindex.Diagnostic.Error]
warnings = [d for d in tu.diagnostics if d.severity == clang.cindex.Diagnostic.Warning]

print(f"\n{len(errors)} errors, {len(warnings)} warnings")

if errors:
    print("\n=== Errors (first 15) ===")
    for d in errors[:15]:
        loc = d.location
        print(f"  {loc.file}:{loc.line}:{loc.column}: {d.spelling}")

# Count classes found
classes = []
for c in tu.cursor.walk_preorder():
    if c.kind == CursorKind.CLASS_DECL and c.is_definition():
        classes.append(c.spelling)

fbx_classes = [c for c in classes if c.startswith("Fbx")]
print(f"\n=== Classes found: {len(fbx_classes)} Fbx* classes ===")
for c in sorted(fbx_classes)[:20]:
    print(f"  {c}")
if len(fbx_classes) > 20:
    print(f"  ... and {len(fbx_classes)-20} more")
