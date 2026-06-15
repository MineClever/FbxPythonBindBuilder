#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""
绑定差距报告生成器 — 对比 FBX SDK API 与现有 SIP 绑定

将 extract_fbx_api.py 和 sip_parser.py 的输出进行对比，
生成缺失绑定的优先级报告。

用法:
    python scripts/gap_report.py                              \
        --api-db build/api_database.json                       \
        --bindings build/existing_bindings.json                \
        --output docs/gap_report.md
"""

from __future__ import annotations

import argparse
import json
import os
import re
import sys
from collections import defaultdict
from datetime import datetime
from typing import Any, Dict, List, Optional, Set, Tuple


# ---------------------------------------------------------------------------
# 优先级分类规则
# ---------------------------------------------------------------------------

# 高优先级模块 — 场景编辑和常见 workflows 必需
HIGH_PRIORITY_MODULES = [
    "fbxstream",       # 自定义 I/O 流
    "fbxsubdiv",       # 细分曲面
    "fbxenvironment",  # 场景环境设置
]

# 中优先级模块 — 有用的扩展功能
MEDIUM_PRIORITY_MODULES = [
    "fbxemitter", "fbxevent", "fbxeventhandler", "fbxlistener",  # 事件系统
    "fbxconstraintcustom", "fbxconstraintutils",                  # 自定义约束
    "fbxbindingentryview", "fbxconstantentryview", "fbxentryview",  # 着色入口视图
    "fbxlayerentryview", "fbxoperatorentryview", "fbxpropertyentryview",
    "fbxsemanticentryview",
    "fbxdualquaternion",    # 对偶四元数
    "fbxxref",              # 交叉引用
    "fbxconnectionpoint",   # 连接点
    "fbxmaterialconverter", "fbxcloneManager",                     # 工具类
    "fbxdeformationsevaluator", "fbxembeddedfilesaccumulator",
    "fbxgeometryconverter",
    "fbxmanipulators",
    "fbxprocessor", "fbxprocessorshaderdependency",
    "fbxprocessorxref", "fbxprocessorxrefuserlib",
    "fbxrootnodeutility", "fbxscenecheckutility",
    "fbxwriter",            # IO writer
]

# 低优先级 — 内部实现 / 平台特定 / 少见用法
LOW_PRIORITY_MODULES = [
    "fbxplugin", "fbxplugincontainer",          # 插件系统
    "fbxpropertyhandle", "fbxpropertypage",     # 属性内部
    "fbxpropertytypes",                          # 属性类型内部
    "fbxgenericnode", "fbxopticalreference",    # 特殊几何
    "fbxproceduralgeometry", "fbxcachedeffect",
    "fbxlimitsutilities",
    "fbxcharacternodename", "fbxhiktofbxcharacter",
    "fbxanimevalclassic", "fbxanimevalstate",
    "fbxlibrary", "fbxreference",              # 场景参考
    "fbxcontainer", "fbxcontainertemplate",
    "fbxgroupname", "fbxobjectmetadata", "fbxobjectscontainer",
    "fbxstatisticsfbx", "fbxbase64coder",      # fileio internal
    "fbxcallbacks", "fbxexternaldocreflistener",
    "fbxfiletokens", "fbxgobo", "fbxiosettingspath",
    # collada
    "fbxcollada", "fbxreadercollada", "fbxwritercollada",
    # renaming strategies (internal)
    "fbxrenamingstrategybase", "fbxrenamingstrategyfbx5",
    "fbxrenamingstrategyfbx6", "fbxrenamingstrategyfbx7",
    "fbxrenamingstrategyutilities",
    # other
    "fbxsurfacematerialutils", "fbxshadingconventions",
    "fbxmodule", "fbxsymbol", "fbxloadingstrategy",
    "fbxscopedloadingdirectory", "fbxscopedloadingfilename",
    "fbxquery", "fbxqueryevent",
]


def classify_priority(header_name: str) -> str:
    """根据头文件名判断绑定优先级。"""
    name_lower = header_name.lower().replace(".h", "").replace("/", "").replace("\\", "")

    # 直接匹配
    for module in HIGH_PRIORITY_MODULES:
        if module in name_lower:
            return "high"
    for module in MEDIUM_PRIORITY_MODULES:
        if module in name_lower:
            return "medium"
    for module in LOW_PRIORITY_MODULES:
        if module in name_lower:
            return "low"

    return "medium"


def normalize_class_name(full_name: str) -> str:
    """从完全限定名中提取简类名。"""
    # FbxEmitter → FbxEmitter
    # FbxLayerElement::ELockMode → ELockMode
    parts = full_name.split("::")
    return parts[-1]


def match_class_name(fbx_class: str, sip_classes: Set[str]) -> bool:
    """检查 FBX 类名是否在 SIP 绑定中存在。"""
    short_name = normalize_class_name(fbx_class)
    if short_name in sip_classes:
        return True

    # 尝试模糊匹配（处理 Fbx vs KFbx 前缀差异）
    for sip_name in sip_classes:
        if sip_name.lower() == short_name.lower():
            return True

    return False


def compare_methods(fbx_methods: List[dict], sip_methods: List[dict]) -> Tuple[Set[str], Set[str]]:
    """对比方法列表，返回 (缺失方法名集合, 需要自定义代码的方法)。"""
    sip_method_names = {m["name"] for m in sip_methods}

    missing = set()
    needs_custom_code = set()

    for fbx_m in fbx_methods:
        name = fbx_m["name"]
        if name not in sip_method_names:
            missing.add(name)

            # 判断是否需要自定义 %MethodCode
            return_type = fbx_m.get("return_type", "")
            if _needs_custom_wrapper(fbx_m):
                needs_custom_code.add(name)

    return missing, needs_custom_code


def _needs_custom_wrapper(method: dict) -> bool:
    """判断方法是否需要自定义 SIP 包装代码。"""
    return_type = method.get("return_type", "")

    # 指针返回（非 Fbx* 类型）
    if "*" in return_type and not return_type.startswith("Fbx"):
        return True

    # void* 返回
    if "void*" in return_type:
        return True

    # 引用参数（可能是 out 参数）
    for param in method.get("parameters", []):
        ptype = param.get("type", "")
        if "&" in ptype and not ptype.startswith("const"):
            return True

    return False


def generate_gap_report(api_db: dict, bindings_db: dict) -> dict:
    """生成差距报告。"""
    fbx_classes = api_db.get("classes", {})
    sip_classes = set(bindings_db.get("classes", {}).keys())

    # 按头文件组织缺失类
    by_header: Dict[str, List[dict]] = defaultdict(list)

    for full_name, cls_info in fbx_classes.items():
        short_name = normalize_class_name(full_name)

        if not match_class_name(full_name, sip_classes):
            # 进一步验证：检查简单名是否匹配
            if short_name not in sip_classes:
                header = cls_info.get("header", "unknown")
                by_header[header].append(cls_info)

    # 分析每个缺失类的详情
    gaps = []
    total_missing_methods = 0
    total_needs_custom = 0

    for header, classes in sorted(by_header.items()):
        header_priority = classify_priority(header)

        for cls_info in classes:
            class_name = cls_info["name"]
            fq_name = cls_info.get("full_name", class_name)

            # 尝试在 SIP 中找到对应的类来对比方法
            sip_class_info = bindings_db.get("classes", {}).get(class_name)

            missing_methods = set()
            needs_custom_code = set()
            total_methods = len(cls_info.get("methods", [])) + len(cls_info.get("static_methods", []))

            if sip_class_info:
                # 方法级对比
                sm = {m["name"] for m in sip_class_info.get("methods", [])} | \
                     {m["name"] for m in sip_class_info.get("static_methods", [])}

                all_fbx_methods = cls_info.get("methods", []) + cls_info.get("static_methods", [])
                for fbx_m in all_fbx_methods:
                    if fbx_m["name"] not in sm:
                        if fbx_m.get("access", "public") == "public":
                            missing_methods.add(fbx_m["name"])
                            if _needs_custom_wrapper(fbx_m):
                                needs_custom_code.add(fbx_m["name"])
            else:
                # 整个类缺失
                all_fbx_methods = cls_info.get("methods", []) + cls_info.get("static_methods", [])
                for fbx_m in all_fbx_methods:
                    if fbx_m.get("access", "public") == "public":
                        missing_methods.add(fbx_m["name"])
                        if _needs_custom_wrapper(fbx_m):
                            needs_custom_code.add(fbx_m["name"])

            total_missing_methods += len(missing_methods)
            total_needs_custom += len(needs_custom_code)

            gaps.append({
                "class_name": class_name,
                "full_name": fq_name,
                "header": header,
                "priority": header_priority,
                "is_struct": cls_info.get("is_struct", False),
                "is_abstract": cls_info.get("is_abstract", False),
                "bases": [b["name"] for b in cls_info.get("bases", [])],
                "total_methods": total_methods,
                "missing_methods": sorted(missing_methods),
                "methods_needing_custom_code": sorted(needs_custom_code),
                "enums": [e["name"] for e in cls_info.get("enums", [])],
                "has_existing_partial_binding": class_name in sip_classes,
            })

    # 按优先级排序
    priority_order = {"high": 0, "medium": 1, "low": 2}
    gaps.sort(key=lambda g: (priority_order.get(g["priority"], 99), g["header"], g["class_name"]))

    return {
        "generated_at": datetime.now().isoformat(),
        "summary": {
            "total_fbx_classes": len(fbx_classes),
            "total_sip_classes": len(sip_classes),
            "missing_classes": len(gaps),
            "missing_methods_total": total_missing_methods,
            "methods_needing_custom_code": total_needs_custom,
            "by_priority": {
                "high": sum(1 for g in gaps if g["priority"] == "high"),
                "medium": sum(1 for g in gaps if g["priority"] == "medium"),
                "low": sum(1 for g in gaps if g["priority"] == "low"),
            },
        },
        "gaps": gaps,
    }


def format_markdown(report: dict) -> str:
    """将差距报告格式化为 Markdown。"""
    s = report["summary"]
    gaps = report["gaps"]

    lines = []
    lines.append("# FBX SDK 绑定差距报告")
    lines.append(f"\n**生成时间**: {report['generated_at']}")
    lines.append("")
    lines.append("## 摘要")
    lines.append("")
    lines.append(f"| 指标 | 数值 |")
    lines.append(f"|------|------|")
    lines.append(f"| FBX SDK 总类数 | {s['total_fbx_classes']} |")
    lines.append(f"| 已绑定 SIP 类数 | {s['total_sip_classes']} |")
    lines.append(f"| **缺失类数** | **{s['missing_classes']}** |")
    lines.append(f"| 缺失方法总数 | {s['missing_methods_total']} |")
    lines.append(f"| 需自定义 %MethodCode | {s['methods_needing_custom_code']} |")
    lines.append(f"| 高优先级缺失 | {s['by_priority']['high']} |")
    lines.append(f"| 中优先级缺失 | {s['by_priority']['medium']} |")
    lines.append(f"| 低优先级缺失 | {s['by_priority']['low']} |")
    lines.append("")

    # 按优先级分组输出
    for priority_label, priority_key in [("高优先级", "high"), ("中优先级", "medium"), ("低优先级", "low")]:
        priority_gaps = [g for g in gaps if g["priority"] == priority_key]
        if not priority_gaps:
            continue

        lines.append(f"## {priority_label} ({len(priority_gaps)} 个类)")
        lines.append("")

        # 表格头
        lines.append("| 类名 | 头文件 | 基类 | 总方法 | 缺失方法 | 需自定义代码 | 状态 |")
        lines.append("|------|--------|------|--------|----------|-------------|------|")

        for g in priority_gaps:
            status = "部分绑定" if g["has_existing_partial_binding"] else "完全缺失"
            if g["is_abstract"]:
                status += " (抽象类)"

            bases_str = ", ".join(g["bases"][:3])  # 最多显示 3 个基类
            if len(g["bases"]) > 3:
                bases_str += f", ..."

            missing_str = ", ".join(g["missing_methods"][:6])
            if len(g["missing_methods"]) > 6:
                missing_str += f" ... (+{len(g['missing_methods']) - 6})"

            custom_str = ", ".join(g["methods_needing_custom_code"][:4])
            if len(g["methods_needing_custom_code"]) > 4:
                custom_str += f" ... (+{len(g['methods_needing_custom_code']) - 4})"

            if not custom_str:
                custom_str = "—"

            lines.append(
                f"| `{g['class_name']}` "
                f"| `{g['header']}` "
                f"| {bases_str} "
                f"| {g['total_methods']} "
                f"| {missing_str} "
                f"| {custom_str} "
                f"| {status} |"
            )
        lines.append("")

    # 详细方法缺失清单（仅高优先级）
    high_gaps = [g for g in gaps if g["priority"] == "high" and g["missing_methods"]]
    if high_gaps:
        lines.append("## 高优先级 — 缺失方法详情")
        lines.append("")
        for g in high_gaps:
            lines.append(f"### `{g['class_name']}` ({g['header']})")
            lines.append("")
            lines.append(f"- 基类: {', '.join(g['bases']) if g['bases'] else '(无)'}")
            lines.append(f"- 总方法数: {g['total_methods']}")
            lines.append(f"- 缺失方法: {len(g['missing_methods'])}")
            lines.append("")
            lines.append("```")
            for m in g["missing_methods"]:
                needs_code = " ⚠️ 需自定义代码" if m in g["methods_needing_custom_code"] else ""
                lines.append(f"  {m}();{needs_code}")
            lines.append("```")
            lines.append("")

    # 脚注
    lines.append("---")
    lines.append(f"\n*报告由 `scripts/gap_report.py` 自动生成，基于 `extract_fbx_api.py` 和 `sip_parser.py` 的输出。*")
    lines.append(f"\n*⚠️ 标记的方法需要自定义 `%MethodCode` 或 `%ConvertToTypeCode`，无法完全自动生成。*")

    return "\n".join(lines)


def format_json(report: dict) -> str:
    """格式化为 JSON。"""
    return json.dumps(report, indent=2, ensure_ascii=False)


# ---------------------------------------------------------------------------
# 命令行入口
# ---------------------------------------------------------------------------

def main():
    parser = argparse.ArgumentParser(
        description="绑定差距报告生成器 — 对比 FBX SDK API 与现有 SIP 绑定"
    )
    parser.add_argument(
        "--api-db", required=True,
        help="FBX API 数据库 JSON 文件 (由 extract_fbx_api.py 生成)"
    )
    parser.add_argument(
        "--bindings", required=True,
        help="现有绑定 JSON 文件 (由 sip_parser.py 生成)"
    )
    parser.add_argument(
        "--output", "-o", default="docs/gap_report.md",
        help="输出报告路径 (默认: docs/gap_report.md，支持 .md 或 .json)"
    )
    parser.add_argument(
        "--format", "-f", choices=["md", "json"], default=None,
        help="输出格式 (默认根据文件后缀名推断)"
    )
    args = parser.parse_args()

    # 加载输入文件
    for filepath, label in [(args.api_db, "API 数据库"), (args.bindings, "绑定数据")]:
        if not os.path.isfile(filepath):
            print(f"错误: {label}文件不存在: {filepath}")
            print("请先运行 extract_fbx_api.py 和 sip_parser.py 生成输入文件。")
            sys.exit(1)

    print(f"正在加载 API 数据库...")
    with open(args.api_db, "r", encoding="utf-8") as f:
        api_db = json.load(f)

    print(f"正在加载现有绑定...")
    with open(args.bindings, "r", encoding="utf-8") as f:
        bindings_db = json.load(f)

    print(f"正在对比分析...")
    report = generate_gap_report(api_db, bindings_db)

    # 确定输出格式
    output_path = args.output
    fmt = args.format
    if fmt is None:
        if output_path.endswith(".json"):
            fmt = "json"
        else:
            fmt = "md"

    # 写入输出
    os.makedirs(os.path.dirname(os.path.abspath(output_path)), exist_ok=True)

    if fmt == "md":
        content = format_markdown(report)
    else:
        content = format_json(report)

    with open(output_path, "w", encoding="utf-8") as f:
        f.write(content)

    s = report["summary"]
    print(f"\n差距报告生成完成!")
    print(f"  FBX SDK 总类数:  {s['total_fbx_classes']}")
    print(f"  已绑定 SIP 类数: {s['total_sip_classes']}")
    print(f"  缺失类数:        {s['missing_classes']}")
    print(f"    - 高优先级:     {s['by_priority']['high']}")
    print(f"    - 中优先级:     {s['by_priority']['medium']}")
    print(f"    - 低优先级:     {s['by_priority']['low']}")
    print(f"  缺失方法总数:    {s['missing_methods_total']}")
    print(f"  输出文件:        {output_path}")


if __name__ == "__main__":
    main()
