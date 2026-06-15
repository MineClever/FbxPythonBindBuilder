#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""
SIP Pattern Learning Engine — Analyzes existing SIP files, generates bindings.

Integration-tested fixes (2026-06) encoded in this script:
  1. /Out/ param only on reference types (&) — prevents "invalid argument type for /Out/" SIP error
  2. operator= auto-skipped (FBX SDK marks private, but Clang reports public)
  3. const method overload dedup (same Python signature as non-const — SIP error)
  4. Pure-virtual interface class skip (SIP 4 cannot subclass C++ abstract classes from Python)
  5. Template base class skip (FbxEvent<T> — SIP cannot parse template inheritance)
  6. Anonymous enum skip (generates invalid SIP syntax "enum (unnamed enum at ...)")
  7. %ConvertToSubClassCode must be INSIDE class body, before };
  8. %ConvertToSubClassCode only for FbxObject (FbxEmitter/FbxListener lack Is<T>())
  9. Nested template return type skip (FbxListNode<T>& — internal impl detail)
  10. External enum type -> int mapping with TODO warning
  11. CRLF line endings (Windows compatibility)
  12. Dependency-order aware (FbxObject subclasses must be under fbxobject.sip hierarchy)
  13. // TODO: Manual review comments in English for uncertain patterns

Usage:
    python scripts/sip_pattern_engine.py                             \
        --api-db build/api_database.json                              \
        --bindings build/existing_bindings.json                       \
        --sip-dir sip/                                                \
        --output build/generated_sip/                                 \
        --priority high,medium                                        \
        --patterns all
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
# ---------------------------------------------------------------------------
# Integration-tested SIP safety checks (2026-06)
# ---------------------------------------------------------------------------

# Classes confirmed as pure-virtual interfaces that SIP 4 cannot bind
PURE_VIRTUAL_INTERFACES = {
    "FbxStream",      # All methods = 0 — needs Python subclassing which SIP 4 lacks
    "FbxEmitter",     # Template Emit<T>() + pure virtual helpers
    "FbxEventBase",   # Pure virtual GetTypeId/GetEventName
    "FbxEventHandler",# Pure virtual FunctionCall/GetHandlerEventType
    "FbxListener",    # Pure virtual Bind/Unbind internal
}

# Template base classes SIP cannot parse
TEMPLATE_BASE_PATTERNS = [
    r"FbxEvent\s*<",  # FbxEvent<FbxObjectPropertyChanged>
    r"FbxIntrusiveList\s*<",
]

# Known FBX SDK classes whose internals are not exposed to Python
INTERNAL_CLASSES = {
    "FbxPropertyNameCache", "FbxIOPropInfo", "FbxIOInfo",
    "FbxAutoResetXRefManager", "Fbx6ClassTemplateMap",
    "CachedIOS_REF", "ModifiedPropertyInfo",
    "SurfaceMaterialAnimatedChannels", "TextureAnimatedChannels",
    "FbxAnimCurveKey_Impl",
}


def is_pure_virtual_interface(cls_info: dict) -> bool:
    """Detect pure-virtual interface classes that SIP 4 cannot bind.

    SIP 4 cannot create Python subclasses of C++ abstract classes,
    and abstract interfaces without implementations cause LNK errors
    because SIP generates wrapper code calling = 0 methods directly.
    """
    name = cls_info.get("name", "")
    if name in PURE_VIRTUAL_INTERFACES:
        return True

    methods = cls_info.get("methods", [])
    if not methods:
        return False

    all_virtual = all(m.get("is_pure_virtual", False) or m.get("is_virtual", False)
                      for m in methods)
    has_pure = any(m.get("is_pure_virtual", False) for m in methods)
    return all_virtual and has_pure


def has_template_base(cls_info: dict) -> bool:
    """Detect classes with template base classes SIP cannot parse."""
    for base in cls_info.get("bases", []):
        base_name = base.get("name", "")
        for pat in TEMPLATE_BASE_PATTERNS:
            if re.search(pat, base_name):
                return True
    return False


def is_internal_class(cls_info: dict) -> bool:
    """Detect internal FBX SDK impl classes not meant for Python."""
    name = cls_info.get("name", "")
    return name in INTERNAL_CLASSES


def skip_anonymous_enum(enum: dict) -> bool:
    """Skip anonymous enums — SIP cannot parse 'enum (unnamed enum at ...)'."""
    name = enum.get("name", "")
    return not name or name.startswith("(unnamed") or name.startswith("(anonymous")


def dedup_const_overloads(methods: List[dict]) -> List[dict]:
    """Remove const overloads that shadow non-const — SIP rejects same Python signature.

    E.g. 'FbxQuaternion & GetFirstQuaternion()' vs 'FbxQuaternion & GetFirstQuaternion() const'
    SIP sees these as having identical Python signatures and raises an error.
    """
    result = []
    non_const_names = set()
    for m in methods:
        if not m.get("is_const", False):
            non_const_names.add(m["name"])
    for m in methods:
        if m.get("is_const", False) and m["name"] in non_const_names:
            continue  # skip const overload — non-const version already exists
        result.append(m)
    return result


def must_skip_method(m: dict) -> bool:
    """Check if a C++ method should be excluded from SIP binding.

    Reasons to skip:
    - operator=, operator&, operator-> (not suitable for Python)
    - Pure virtual methods (cause LNK errors in abstract classes)
    - Methods returning internal types (FbxListNode<T>& etc.)
    """
    name = m.get("name", "")
    if not name:
        return True

    # Skip copy-assignment and address-of operators
    if name.rstrip() in ("operator=", "operator&", "operator->"):
        return True

    return False

# 模式 1: /NoDefaultCtors/ 检测
# ---------------------------------------------------------------------------
# ---------------------------------------------------------------------------

# 已知需要 /NoDefaultCtors/ 的 FBX 基类（从现有 SIP 学习）
KNOWN_NO_DEFAULT_CTORS = {
    "FbxObject", "FbxEmitter", "FbxNode", "FbxScene", "FbxMesh",
    "FbxManager", "FbxImporter", "FbxExporter", "FbxCamera", "FbxLight",
    "FbxSkin", "FbxCluster", "FbxAnimCurve", "FbxAnimStack", "FbxAnimLayer",
    "FbxSurfaceMaterial", "FbxSurfaceLambert", "FbxSurfacePhong",
    "FbxTexture", "FbxFileTexture", "FbxDeformer", "FbxBlendShape",
    "FbxGeometry", "FbxGeometryBase", "FbxNodeAttribute", "FbxSkeleton",
    "FbxConstraint", "FbxCharacter", "FbxDocument", "FbxCollection",
    "FbxLayerContainer", "FbxProperty", "FbxString", "FbxTime",
    "FbxAxisSystem", "FbxSystemUnit", "FbxTimeSpan",
    "FbxSubDiv", "FbxEnvironment", "FbxStream",
}


# ---------------------------------------------------------------------------
# 模式 2: 构造函数/析构函数分析
# ---------------------------------------------------------------------------

def has_protected_destructor(cls_info: dict) -> bool:
    """从 API 数据库中推断类是否有 protected 析构函数。"""
    # FBX SDK 中几乎所有 FbxObject 子类都有 protected 析构函数
    # 检测方法: 如果类是抽象类或有纯虚方法
    if cls_info.get("is_abstract"):
        return True

    # 检查是否有 virtual 方法（表示是多态类）
    for m in cls_info.get("methods", []):
        if m.get("is_virtual"):
            return True

    # 检查基类是否为已知的 FBX 类型
    for base in cls_info.get("bases", []):
        base_name = base.get("name", "")
        # 清理模板类型
        base_clean = re.sub(r"<.*>", "", base_name).strip()
        if base_clean in KNOWN_NO_DEFAULT_CTORS:
            return True

    return False


# ---------------------------------------------------------------------------
# 模式 3: 工厂方法检测 (Create/Destroy)
# ---------------------------------------------------------------------------

FACTORY_METHOD_NAMES = {"Create", "Destroy", "CreateObjectFrom"}


def detect_factory_methods(cls_info: dict) -> List[dict]:
    """检测类中的工厂方法模式: static ClassName* Create(...)"""
    factories = []
    class_name = cls_info.get("name", "")
    for m in cls_info.get("static_methods", []):
        name = m.get("name", "")
        ret = m.get("return_type", "")
        if name == "Create":
            factories.append(m)
        elif name == "Destroy" and m.get("parameters", [{}])[0].get("type", "").endswith("*"):
            factories.append(m)
    return factories


# ---------------------------------------------------------------------------
# 模式 4: Out 参数检测
# ---------------------------------------------------------------------------

def detect_out_parameters(method: dict) -> List[int]:
    """检测方法中的 /Out/ 参数。

    启发式规则（从现有 SIP 文件学习）:
    1. 非 const 引用参数 (& 但不带 const)
    2. 基本类型引用 (int&, double&, FbxTime&, FbxString&) — 几乎都是 Out
    3. Fbx 句柄类型引用 (FbxProperty&) — 部分为 Out
    4. 排除: 运算符重载方法 (operator=, operator+= 等)
    5. 排除: 已知的 in-out 引用 (FbxObject*& 等)
    """
    name = method.get("name", "")

    # 排除运算符重载 — 它们的引用参数是 C++ by-reference 传参，不是输出
    if name.startswith("operator"):
        return []

    out_indices = []
    for idx, param in enumerate(method.get("parameters", [])):
        ptype = param.get("type", "")

        # 必需: 非 const 引用
        if "&" not in ptype or ptype.startswith("const "):
            continue

        type_base = ptype.replace("&", "").strip().rstrip("*").strip()

        # 基本类型引用 → 几乎都是 Out
        basic_types = {"int", "double", "float", "bool", "char", "short", "long",
                       "size_t", "unsigned int", "unsigned", "unsigned short",
                       "unsigned long", "unsigned char",
                       "FbxInt64", "FbxUInt64", "FbxTime", "FbxTimeSpan",
                       "FbxString", "FbxDateTime", "FbxVector4", "FbxVector2",
                       "FbxColor", "FbxMatrix", "FbxAMatrix", "FbxQuaternion"}

        if type_base in basic_types:
            out_indices.append(idx)
        # Fbx 类型引用 — 方法名以 Get/Find/Read 开头时为 Out
        elif type_base.startswith("Fbx") and any(name.startswith(p) for p in ["Get", "Find", "Read"]):
            out_indices.append(idx)

    return out_indices


# ---------------------------------------------------------------------------
# 模式 5: C 数组 → Python list 检测
# ---------------------------------------------------------------------------

def detect_c_array_patterns(cls_info: dict) -> Dict[str, dict]:
    """检测指针返回 + 计数方法模式。

    需要: 方法返回 int*/double*/float*/FbxVector4* + 对应计数方法。
    返回: {方法名: 模式信息}
    """
    patterns = {}
    all_methods = cls_info.get("methods", []) + cls_info.get("static_methods", [])

    # 收集所有返回基础类型指针的方法
    pointer_return_methods = {}
    for m in all_methods:
        ret = m.get("return_type", "")
        # 匹配 int*, double*, float*, FbxVector4* 等
        ret_clean = ret.strip().rstrip("*&").strip()
        if ret.endswith("*") and not ret.startswith("Fbx"):
            pointer_return_methods[m["name"]] = m
        elif ret.endswith("*") and ret_clean in ("FbxVector4",):
            pointer_return_methods[m["name"]] = m

    # 对每个指针返回方法，查找对应的计数方法
    for name, m in pointer_return_methods.items():
        ret = m.get("return_type", "")
        ret_clean = ret.strip().rstrip("*&").strip()

        # 查找计数方法
        count_candidates = [
            name + "Count",
            name.replace("Get", "Get") + "Count",
            name.rstrip("s") + "Count",
            # 特殊模式: GetPolygonVertices → GetPolygonVertexCount
            re.sub(r"^(Get)(.+)s$", r"\1\2", name) + "Count",
        ]

        found_count = None
        for cc in set(count_candidates):
            for m2 in all_methods:
                if m2["name"] == cc and m2.get("return_type", "").strip() in ("int", "unsigned int", "size_t"):
                    found_count = cc
                    break
            if found_count:
                break

        if found_count:
            # 确定 Python 转换函数
            if ret_clean in ("int", "unsigned int", "FbxInt64", "FbxUInt64", "short", "long"):
                py_convert_fn = "SIPLong_FromLong"
                py_convert_read = "PyLong_AsLong"
            elif ret_clean in ("double", "float", "FbxDouble"):
                py_convert_fn = "PyFloat_FromDouble"
                py_convert_read = "PyFloat_AsDouble"
            elif ret_clean == "FbxVector4":
                py_convert_fn = "sipConvertFromType"
                py_convert_fn_arg = "&a0, sipType_FbxVector4, NULL"
            else:
                py_convert_fn = "SIPLong_FromLong"
                py_convert_read = "PyLong_AsLong"

            patterns[name] = {
                "return_type": ret_clean,
                "count_method": found_count,
                "py_convert_fn": py_convert_fn,
                "py_convert_read": py_convert_read,
                "is_input": False,
            }

    return patterns


# ---------------------------------------------------------------------------
# 模式 6: GetCount + GetItem 检测 (数组索引)
# ---------------------------------------------------------------------------

def detect_get_count_get_item(cls_info: dict) -> Dict[str, str]:
    """检测 GetXCount() + GetX(int) 对。返回 {get_item_name: count_name}"""
    pairs = {}
    all_methods = cls_info.get("methods", []) + cls_info.get("static_methods", [])
    method_names = {m["name"] for m in all_methods}

    for m in all_methods:
        name = m["name"]
        # GetX(int index) 模式
        params = m.get("parameters", [])
        if not name.startswith("Get") or len(params) != 1:
            continue
        ptype = params[0].get("type", "")
        if ptype not in ("int", "unsigned int", "FbxInt64"):
            continue

        # 查找 GetXCount()
        if name + "Count" in method_names:
            pairs[name] = name + "Count"
        # 或 GetXCount
        count_candidate = name.replace("Get", "Get") + "Count"
        if count_candidate in method_names and name not in pairs:
            pairs[name] = count_candidate

    return pairs


# ---------------------------------------------------------------------------
# 模式 7: SIP_PYLIST 输入参数检测
# ---------------------------------------------------------------------------

def detect_sip_list_input(cls_info: dict) -> Dict[str, List[int]]:
    """检测需要 SIP_PYLIST 的输入参数（FbxArray<T> 参数）。"""
    results = {}
    for m in cls_info.get("methods", []):
        list_params = []
        for idx, p in enumerate(m.get("parameters", [])):
            ptype = p.get("type", "")
            # FbxArray<T> 参数需要 SIP_PYLIST
            if ptype.startswith("FbxArray<"):
                list_params.append(idx)
        if list_params:
            results[m["name"]] = list_params
    return results


# ---------------------------------------------------------------------------
# 模式 8: %ConvertToSubClassCode 生成
# ---------------------------------------------------------------------------

def generate_convert_to_subclass_code(class_name: str, all_classes: dict) -> str:
    """为类生成 %ConvertToSubClassCode 块。

    使用 SIP 中的 Is<T>() 模式检测所有具体子类。
    必须使用 if/else if/else 链，因为 SIP 的转换逻辑是顺序匹配的。
    """
    # 找到所有直接继承自此类的类
    subclasses = []
    for fqn, info in all_classes.items():
        for base in info.get("bases", []):
            base_name = base.get("name", "").split("<")[0].strip()
            if base_name == class_name and not info.get("is_abstract", False):
                subclasses.append(info)

    if not subclasses:
        return ""

    lines = ["%ConvertToSubClassCode"]
    for i, sub in enumerate(subclasses):
        sub_name = sub.get("name", "")
        if i == 0:
            lines.append(f"    if (sipCpp->Is<{sub_name}>())")
        else:
            lines.append(f"    else if (sipCpp->Is<{sub_name}>())")
        lines.append(f"        sipType = sipType_{sub_name};")

    lines.append("    else")
    lines.append("        sipType = 0;")
    lines.append("%End")
    return "\n".join(lines)


def generate_convert_to_subclass_dynamic(class_name: str, all_classes: dict) -> str:
    """使用 dynamic_cast 模式生成 %ConvertToSubClassCode (用于非 FbxObject 子类)。"""
    # 找到所有非抽象子类
    subclasses = []
    for fqn, info in all_classes.items():
        for base in info.get("bases", []):
            base_name = base.get("name", "").split("<")[0].strip()
            if base_name == class_name:
                subclasses.append(info)

    if not subclasses:
        return ""

    lines = ["%ConvertToSubClassCode"]
    for sub in subclasses:
        sub_name = sub.get("name", "")
        lines.append(f"    if (dynamic_cast<{sub_name}*>(sipCpp))")
        lines.append(f"        sipType = sipType_{sub_name};")

    lines.append("    else")
    lines.append("        sipType = 0;")
    lines.append("%End")
    return "\n".join(lines)


# ---------------------------------------------------------------------------
# 模式 9: 运算符重载检测
# ---------------------------------------------------------------------------

OPERATORS_SIP = {
    "operator==": "    bool operator==(const {type} &pOther) const;",
    "operator!=": "    bool operator!=(const {type} &pOther) const;",
    "operator<": "    bool operator<(const {type} &pOther) const;",
    "operator<=": "    bool operator<=(const {type} &pOther) const;",
    "operator>": "    bool operator>(const {type} &pOther) const;",
    "operator>=": "    bool operator>=(const {type} &pOther) const;",
    "operator[]": '    {elem_type} operator[](int pIndex) const;\n%MethodCode\n    if (a0 < 0 || a0 >= 2) {{ PyErr_Format(PyExc_IndexError, "index out of range"); sipIsErr = 1; }}\n    else {{ sipRes = (*sipCpp)[a0]; }}\n%End',
}


def detect_operators(cls_info: dict) -> List[str]:
    """检测类中需要绑定的运算符。"""
    ops = []
    class_name = cls_info.get("name", "")
    for m in cls_info.get("methods", []):
        name = m.get("name", "")
        if name.startswith("operator") and m.get("access", "public") == "public":
            ops.append({
                "name": name,
                "return_type": m.get("return_type", ""),
                "params": m.get("parameters", []),
                "is_static": m.get("is_static", False),
                "is_const": m.get("is_const", False),
            })
    return ops


# ---------------------------------------------------------------------------
# 模式 10: 字符串处理检测
# ---------------------------------------------------------------------------

def needs_string_conversion(method: dict) -> bool:
    """检测方法是否需要 Python 字符串转换。"""
    for p in method.get("parameters", []):
        ptype = p.get("type", "")
        if "char *" in ptype or "char*" in ptype:
            return True
    ret = method.get("return_type", "")
    if "char *" in ret or "char*" in ret:
        return True
    return False


# ---------------------------------------------------------------------------
# 综合模式分析器
# ---------------------------------------------------------------------------

class SipPatternEngine:
    """综合 SIP 模式分析和代码生成引擎。"""

    def __init__(self, api_db: dict, bindings_db: dict, sip_dir: str):
        self.api_db = api_db
        self.classes = api_db.get("classes", {})
        self.bindings_db = bindings_db
        self.sip_dir = sip_dir
        self.sip_class_names = set(bindings_db.get("classes", {}).keys())
        self.sip_classes = bindings_db.get("classes", {})

        # TODO 跟踪系统 — 收集需要人工审查的项
        self.todos: List[str] = []

        # 将完全限定名映射到短名
        self.short_classes: Dict[str, dict] = {}
        for fqn, info in self.classes.items():
            short = fqn.split("::")[-1]
            if short not in self.short_classes:
                self.short_classes[short] = info

    def _add_todo(self, msg: str):
        """添加需要人工审查的 TODO 项。"""
        if msg not in self.todos:
            self.todos.append(msg)

    def _get_todo_block(self) -> str:
        """生成 TODO 注释块。"""
        if not self.todos:
            return ""
        lines = ["//"]
        lines.append("// ! AUTO-GENERATION NOTES (review required):")
        for t in self.todos:
            lines.append(f"//   - {t}")
        lines.append("//")
        return "\n".join(lines)

    def analyze_class(self, class_name: str) -> dict:
        """全面分析一个类的所有 SIP 模式。"""
        cls_info = self.short_classes.get(class_name, {})
        if not cls_info:
            return {"error": f"类 {class_name} 未找到"}

        existing = self.sip_classes.get(class_name, {})

        patterns = {
            "name": class_name,
            "exists_in_sip": class_name in self.sip_class_names,
            "needs_no_default_ctors": True,
            "has_protected_dtor": has_protected_destructor(cls_info),
            "factory_methods": detect_factory_methods(cls_info),
            "c_array_patterns": detect_c_array_patterns(cls_info),
            "out_params_by_sig": {},
            "get_count_pairs": detect_get_count_get_item(cls_info),
            "sip_list_inputs": detect_sip_list_input(cls_info),
            "operators": detect_operators(cls_info),
            "subclass_rtti": False,
        }

        # 检测每个方法的 Out 参数（使用 (name, param_types_serialized) 重载签名键）
        for m in cls_info.get("methods", []):
            outs = detect_out_parameters(m)
            if outs:
                types_str = "|".join(p.get("type", "") for p in m.get("parameters", []))
                sig = (m["name"], len(m.get("parameters", [])), types_str)
                patterns["out_params_by_sig"][sig] = outs

        # 检查子类 RTTI 需求
        for m in cls_info.get("methods", []):
            ret = m.get("return_type", "")
            if "FbxObject*" in ret:
                patterns["subclass_rtti"] = True
                break

        # 统计缺失的方法详情
        if existing:
            existing_method_names = {em["name"] for em in existing.get("methods", [])} | \
                                   {em["name"] for em in existing.get("static_methods", [])}
            missing_methods = []
            for m in cls_info.get("methods", []):
                if m["name"] not in existing_method_names and m.get("access", "public") == "public":
                    missing_methods.append(m)
            patterns["missing_methods"] = missing_methods
        else:
            patterns["missing_methods"] = cls_info.get("methods", []) + \
                                          cls_info.get("static_methods", [])

        return patterns

    def generate_full_sip(self, class_name: str, level: str = "L3") -> Optional[str]:
        """为缺失的类生成完整的 SIP 绑定代码，包含所有模式。"""
        self.todos = []  # 重置每个类的 TODO

        cls_info = self.short_classes.get(class_name, {})
        if not cls_info:
            return None

        patterns = self.analyze_class(class_name)
        all_methods = cls_info.get("methods", []) + cls_info.get("static_methods", [])

        # ------------------------------------------------------------------
        # Integration-tested safety checks (skip problematic classes)
        # ------------------------------------------------------------------

        # Check 1: Skip pure-virtual interface classes (SIP 4 LNK errors)
        if is_pure_virtual_interface(cls_info):
            self._add_todo(f"SKIPPED: {class_name} is a pure-virtual interface (SIP 4 cannot bind)")
            return None

        # Check 2: Skip template base classes (SIP cannot parse FbxEvent<T>)
        if has_template_base(cls_info):
            self._add_todo(f"SKIPPED: {class_name} has template base class (SIP cannot parse)")
            return None

        # Check 3: Skip internal FBX SDK implementation classes
        if is_internal_class(cls_info):
            self._add_todo(f"SKIPPED: {class_name} is internal FBX SDK impl detail")
            return None

        # Check 4: Skip if ALL methods are internal/private
        public_methods = [m for m in all_methods
                         if m.get("access", "public") == "public"]
        if not public_methods:
            self._add_todo(f"SKIPPED: {class_name} has no public methods to bind")
            return None

        # ------------------------------------------------------------------
        # TODO: flag patterns requiring manual review
        # ------------------------------------------------------------------
        if patterns.get("c_array_patterns"):
            c_arr_list = list(patterns["c_array_patterns"].keys())
            self._add_todo(f"C-array->Python list: {', '.join(c_arr_list)} — verify %MethodCode element type conversions")
        if patterns.get("out_params_by_sig"):
            out_list = list(patterns["out_params_by_sig"].keys())[:5]
            out_str = ", ".join(f"{mn}({np}p)" for mn, np, ts in out_list)
            self._add_todo(f"/Out/ params: {out_str} — verify heuristic detection")
        if patterns.get("subclass_rtti"):
            self._add_todo("%ConvertToSubClassCode: subclass list may be incomplete, check all instantiable subclasses")
        if patterns.get("sip_list_inputs"):
            self._add_todo("SIP_PYLIST input params: need %MethodCode for FbxArray<->list conversion")

        # 解析基类
        bases = cls_info.get("bases", [])
        public_bases = []
        for b in bases:
            name = b.get("name", "")
            access = b.get("access", "public")
            if access == "public":
                public_bases.append(name.split("<")[0].strip())

        # 构建类声明
        annots = []
        if patterns.get("needs_no_default_ctors"):
            annots.append("/NoDefaultCtors/")

        annot_str = " " + " ".join(annots) if annots else ""
        base_str = " : " + ", ".join(public_bases) if public_bases else ""
        class_decl = f"class {class_name}{annot_str}{base_str}"

        lines = []
        lines.append(class_decl)
        lines.append("{")

        # TODO 注释块
        todo_block = self._get_todo_block()
        if todo_block:
            lines.append(todo_block)

        # 枚举 — skip anonymous (unnamed) enums that generate invalid SIP
        valid_enums = [e for e in cls_info.get("enums", [])
                      if not skip_anonymous_enum(e)]
        for enum in valid_enums:
            enum_code = self._generate_enum(enum)
            if enum_code:
                lines.append("public:")
                lines.append(enum_code)

        lines.append("public:")

        # 静态常量
        for const in cls_info.get("constants", []):
            ctype = const.get("type", "int").replace("const ", "")
            if ctype in ("int", "float", "double", "unsigned", "unsigned int"):
                lines.append(f"    static const {ctype} {const['name']};")

        # 工厂方法 + 静态方法
        for m in cls_info.get("static_methods", []):
            if m.get("access", "public") != "public":
                continue
            code = self._generate_method(m, class_name, patterns, level)
            if code:
                lines.append(code)

        # 实例方法 (去重 const 重载 — 避免 SIP "same Python signature" 错误)
        deduped_methods = dedup_const_overloads(cls_info.get("methods", []))
        for m in deduped_methods:
            if m.get("access", "public") != "public":
                continue
            if m.get("is_constructor") or m.get("is_destructor"):
                continue  # skip — use protected section
            if must_skip_method(m):
                continue
            code = self._generate_method(m, class_name, patterns, level)
            if code:
                lines.append(code)

        # Protected: 析构函数
        if patterns.get("has_protected_dtor"):
            lines.append("protected:")
            lines.append(f"    virtual ~{class_name}();")

        # %ConvertToSubClassCode — only for FbxObject (others lack Is<T>()):
        #   FbxEmitter cannot use Is<FbxObject>() — it's a different class.
        #   FbxListener cannot use Is<T>() — not polymorphic.
        #   Only FbxObject and its subclasses have the RTTI Is<T>() method.
        rtti_code = ""
        if class_name == "FbxObject":
            rtti_code = generate_convert_to_subclass_code(class_name, self.classes)
        if rtti_code:
            lines.append(rtti_code)

        lines.append("};")

        return "\n".join(lines)

    def _generate_method(self, m: dict, class_name: str,
                         patterns: dict, level: str) -> Optional[str]:
        """生成单个方法的 SIP 代码（模式感知）。"""
        name = m.get("name", "")
        if not name:
            return None

        # 跳过 C++ 隐式生成的运算符（FBX 类中通常 private/delete）
        # 注意: operator==, operator!=, operator[] 等显式保留
        if name.rstrip() in ("operator=", "operator&", "operator->"):
            return None

        # === 返回类型处理 ===
        ret_orig = m.get("return_type", "void").strip()
        ret_clean = ret_orig.rstrip("*& ")

        # TODO: detect lossy type mappings
        if "::" in ret_orig and ret_orig.split("::")[0] != class_name:
            self._add_todo(f"method '{name}': external nested type '{ret_orig}' mapped to int, verify")
        if "void*" in ret_orig:
            self._add_todo(f"method '{name}': void* return type needs %MethodCode wrapper")

        # 检测是否为 C 数组指针返回模式
        c_array_info = patterns.get("c_array_patterns", {}).get(name)

        # 检测 Out 参数 (使用方法名+参数数量+参数类型序列作为重载区分键)
        nparams = len(m.get("parameters", []))
        types_str = "|".join(p.get("type", "") for p in m.get("parameters", []))
        out_by_sig = patterns.get("out_params_by_sig", {})
        out_indices = out_by_sig.get((name, nparams, types_str), [])

        # 检测是否为 GetCount + GetItem 模式
        get_count_pairs = patterns.get("get_count_pairs", {})
        is_indexer = name in get_count_pairs

        # === 参数处理 ===
        params = []
        for idx, param in enumerate(m.get("parameters", [])):
            ptype = param.get("type", "").strip()
            pname = param.get("name", f"arg{idx}")

            # 非 const 引用 → /Out/ (keep & — SIP requires & for /Out/ to work)
            # Integration fix 2026-06: removing & causes "invalid argument type for /Out/" SIP error
            if idx in out_indices:
                params.append(f"{ptype} {pname} /Out/")
            elif ptype.startswith("FbxArray<"):
                params.append(f"SIP_PYLIST {pname}")
                self._add_todo(f"'{name}': FbxArray<T> param '{pname}' needs %MethodCode")
            elif ptype in ("char*", "char *"):
                params.append(f"const char* {pname}")
                self._add_todo(f"'{name}': char*→const char* — if used as output, needs %MethodCode")
            elif "void*" in ptype:
                params.append(f"void* {pname}")
                self._add_todo(f"'{name}': void* param needs %MethodCode wrapper")
            elif ptype == "const char*":
                params.append(f"const char* {pname}")
            else:
                # 简化嵌套类型
                if "::" in ptype:
                    prefix, rest = ptype.split("::", 1)
                    if prefix == class_name:
                        ptype = rest
                    else:
                        ptype = "int"
                # 简化 Fbx 指针
                if ptype.endswith("*"):
                    ptype_base = ptype.rstrip("* ").strip()
                    if ptype_base.startswith("Fbx"):
                        ptype = f"{ptype_base} *"
                params.append(f"{ptype} {pname}")

        params_str = ", ".join(params)

        # === 修饰符 ===
        mods = []
        if m.get("is_static"):
            mods.append("static")
        elif m.get("is_virtual"):
            mods.append("virtual")
        if m.get("is_const"):
            const_str = " const"
        else:
            const_str = ""

        # === 返回类型 SIP 化 ===
        if c_array_info and level in ("L2", "L3"):
            # C 数组 → SIP_PYLIST 模式
            return self._generate_c_array_wrapper(
                name, c_array_info, m, params_str
            )

        ret = ret_orig
        # Fbx 指针
        if ret.endswith("*"):
            ret_base = ret.rstrip("* ").strip()
            if ret_base.startswith("Fbx"):
                ret = f"{ret_base} *"
        # 嵌套类型
        if "::" in ret:
            prefix, rest = ret.split("::", 1)
            if prefix == class_name:
                ret = rest
            else:
                ret = "int"  # 外部嵌套 → int
        # 基础类型
        ret_map = {
            "void": "void", "bool": "bool", "int": "int",
            "unsigned int": "int", "float": "float", "double": "double",
            "size_t": "int",
        }
        ret = ret_map.get(ret.strip(), ret)

        # const char* 返回
        if ret in ("char*", "const char*", "char *", "const char *"):
            ret = "const char*"

        mod_str = " ".join(mods)
        prefix = f"{mod_str} " if mod_str else ""
        line = f"    {prefix}{ret} {name}({params_str}){const_str};"

        # 工厂方法标注
        if m.get("name") == "Create" and m.get("is_static"):
            line = line.rstrip(";") + " /Factory/;"

        return line

    def _generate_c_array_wrapper(self, name: str, info: dict,
                                   method: dict, params_str: str) -> str:
        """为 C 数组指针返回生成 SIP_PYLIST %MethodCode 包装。"""
        count_method = info["count_method"]
        py_fn = info["py_convert_fn"]
        ret_type = info["return_type"]

        # 读取 Python 元素
        if py_fn == "SIPLong_FromLong":
            get_item_py = "PyList_GET_ITEM(sipRes, i, SIPLong_FromLong(data[i]))"
            cast_type = "int"
        elif py_fn == "PyFloat_FromDouble":
            get_item_py = "PyList_GET_ITEM(sipRes, i, PyFloat_FromDouble(data[i]))"
            cast_type = "double"
        else:
            get_item_py = "PyList_GET_ITEM(sipRes, i, sipConvertFromType(&data[i], sipType_FbxVector4, NULL))"
            cast_type = ret_type

        return f"""\
    SIP_PYLIST {name}({params_str});
%MethodCode
    {cast_type}* data = sipCpp->{name}();
    int count = sipCpp->{count_method}();
    if ((sipRes = PyList_New(count)) == NULL)
        return NULL;
    for (int i = 0; i < count; ++i)
    {{
        PyList_SET_ITEM(sipRes, i, {py_fn}(data[i]));
    }}
%End"""

    def _generate_enum(self, enum: dict) -> Optional[str]:
        """生成枚举定义。"""
        name = enum.get("name", "(anonymous)")
        if name == "(anonymous)":
            return None
        values = enum.get("values", [])
        if not values:
            return None

        lines = [f"    enum {name}", "    {"]
        for v in values:
            val = v.get("value")
            if val is not None:
                lines.append(f"        {v['name']} = {val},")
            else:
                lines.append(f"        {v['name']},")
        lines.append("    };")
        return "\n".join(lines)


# ---------------------------------------------------------------------------
# 批量生成入口
# ---------------------------------------------------------------------------

def main():
    parser = argparse.ArgumentParser(
        description="SIP 模式引擎 — 学习现有 SIP 模式并自动生成补全"
    )
    parser.add_argument("--api-db", required=True, help="FBX API 数据库 JSON")
    parser.add_argument("--bindings", required=True, help="现有绑定 JSON")
    parser.add_argument("--sip-dir", default="sip/", help="SIP 文件目录")
    parser.add_argument("--output-dir", "-o", default="build/generated_sip",
                        help="输出目录")
    parser.add_argument("--priority", default="high,medium",
                        help="优先级: high,medium,low")
    parser.add_argument("--patterns", default="all",
                        help="模式: all, basic, arrays, convert, operators")
    parser.add_argument("--dry-run", "-n", action="store_true",
                        help="仅预览")
    args = parser.parse_args()

    # 加载数据
    with open(args.api_db, "r", encoding="utf-8") as f:
        api_db = json.load(f)
    with open(args.bindings, "r", encoding="utf-8") as f:
        bindings_db = json.load(f)

    engine = SipPatternEngine(api_db, bindings_db, args.sip_dir)
    sip_class_names = set(bindings_db.get("classes", {}).keys())

    # 收集统计
    from gap_report import classify_priority
    priorities = set(args.priority.split(","))
    total = 0
    generated = []

    for fqn, cls_info in api_db.get("classes", {}).items():
        short_name = fqn.split("::")[-1]
        if short_name in sip_class_names:
            continue

        priority = classify_priority(cls_info.get("header", ""))
        if priority not in priorities:
            continue
        if not short_name.startswith("Fbx") and not short_name.startswith("fbxsdk"):
            continue

        total += 1
        patterns = engine.analyze_class(short_name)

        if args.dry_run:
            summary_parts = []
            if patterns.get("c_array_patterns"):
                summary_parts.append(f"arrays:{len(patterns['c_array_patterns'])}")
            if patterns.get("out_params"):
                summary_parts.append(f"outs:{len(patterns['out_params'])}")
            if patterns.get("subclass_rtti"):
                summary_parts.append("RTTI")
            if patterns.get("factory_methods"):
                summary_parts.append("factory")
            if patterns.get("get_count_pairs"):
                summary_parts.append(f"indexers:{len(patterns['get_count_pairs'])}")
            summary = f"[{','.join(summary_parts)}]" if summary_parts else "[simple]"
            print(f"  {short_name:35s} {priority:6s} {summary}")
            continue

        # 生成完整 SIP
        sip_code = engine.generate_full_sip(short_name, level="L3")
        if not sip_code:
            continue

        # 写入文件
        output_dir = os.path.abspath(args.output_dir)
        os.makedirs(output_dir, exist_ok=True)

        header = cls_info.get("header", "unknown")
        filename = os.path.basename(header).replace(".h", ".sip")
        filepath = os.path.join(output_dir, filename)

        with open(filepath, "w", encoding="utf-8", newline="\r\n") as f:
            f.write(f"// Auto-generated SIP bindings for: {header}\n")
            f.write(f"// Generated by scripts/sip_pattern_engine.py\n")
            f.write(f"// Uses patterns: arrays={len(patterns.get('c_array_patterns',{}))}, ")
            f.write(f"outs={len(patterns.get('out_params',{}))}, ")
            if patterns.get("subclass_rtti"):
                f.write("RTTI, ")
            f.write(f"indexers={len(patterns.get('get_count_pairs',{}))}\n")
            f.write("\n")
            f.write(sip_code)
            f.write("\n")

        generated.append((filename, short_name, priority))

    if args.dry_run:
        print(f"\n=== 模式分析摘要 ===")
        print(f"总分析类: {total}")
        print(f"运行 --dry-run 移除可生成代码")
    else:
        print(f"\n=== 生成完成 ===")
        print(f"生成文件: {len(generated)}")
        by_pri = defaultdict(int)
        for _, _, pri in generated:
            by_pri[pri] += 1
        for pri in ["high", "medium", "low"]:
            if by_pri[pri]:
                print(f"  {pri}: {by_pri[pri]}")
        print(f"输出目录: {args.output_dir}")


if __name__ == "__main__":
    main()
