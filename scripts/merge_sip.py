#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""
Merge 脚本 — 将生成的 SIP 文件合并到 sip/ 目录

用法:
    # 预览合并（dry-run）
    python scripts/merge_sip.py --generated build/generated_sip_pattern --sip-dir sip/ --dry-run

    # 执行合并
    python scripts/merge_sip.py --generated build/generated_sip_pattern --sip-dir sip/

    # 同时更新 fbx_module.sip
    python scripts/merge_sip.py --generated build/generated_sip_pattern --sip-dir sip/ --update-module

功能:
    1. 将生成文件中全新的 .sip 直接复制到 sip/
    2. 对于已存在的 .sip 文件，将缺失的类追加到文件末尾（保留现有内容）
    3. 可选: 在 fbx_module.sip 中添加 %Include 指令
"""

from __future__ import annotations

import argparse
import os
import re
import shutil
import sys
from collections import defaultdict
from typing import List, Set


def find_new_classes(content: str) -> Set[str]:
    """从 SIP 文件内容中提取类名。"""
    classes = set()
    for line in content.split("\n"):
        line = line.strip()
        # 匹配 class ClassName : Base 或 class ClassName
        m = re.match(r"^(class|struct)\s+(\w+)", line)
        if m:
            classes.add(m.group(2))
    return classes


def find_existing_classes(filepath: str) -> Set[str]:
    """从现有 SIP 文件中提取类名。"""
    if not os.path.isfile(filepath):
        return set()
    with open(filepath, "r", encoding="utf-8") as f:
        return find_new_classes(f.read())


def get_sip_filename_from_content(content: str) -> str:
    """尝试从生成文件中推断 SIP 文件名（从注释或类名）。"""
    lines = content.split("\n")
    for line in lines[:5]:
        m = re.search(r"for:\s*(\S+)", line)
        if m:
            basename = os.path.basename(m.group(1).replace("\\", "/"))
            return basename.replace(".h", ".sip")
    return None


def merge_generated_to_sip(generated_dir: str, sip_dir: str,
                           dry_run: bool = False,
                           update_module: bool = False) -> dict:
    """将生成的 SIP 文件合并到 sip/ 目录。"""
    result = {
        "new_files": [],
        "appended": [],
        "skipped": [],
        "module_includes": [],
    }

    sip_dir = os.path.abspath(sip_dir)
    generated_dir = os.path.abspath(generated_dir)

    if not os.path.isdir(generated_dir):
        print(f"错误: 生成目录不存在: {generated_dir}")
        return result

    if not os.path.isdir(sip_dir):
        print(f"错误: SIP 目录不存在: {sip_dir}")
        return result

    generated_files = sorted([f for f in os.listdir(generated_dir) if f.endswith(".sip")])
    print(f"发现 {len(generated_files)} 个生成的 SIP 文件\n")

    for filename in generated_files:
        gen_path = os.path.join(generated_dir, filename)
        sip_path = os.path.join(sip_dir, filename)

        with open(gen_path, "r", encoding="utf-8") as f:
            gen_content = f.read()

        gen_classes = find_new_classes(gen_content)

        if not os.path.isfile(sip_path):
            # 全新文件
            if dry_run:
                print(f"  [NEW]  {filename} ({', '.join(gen_classes)})")
            result["new_files"].append(filename)
            if not dry_run:
                shutil.copy2(gen_path, sip_path)
                print(f"  [NEW]  {filename} — 已复制")
            continue

        # 已存在的文件 → 追加缺失的类
        existing_classes = find_existing_classes(sip_path)
        missing_classes = gen_classes - existing_classes

        if not missing_classes:
            result["skipped"].append(filename)
            continue

        # 提取缺失类的代码块
        add_blocks = []
        gen_lines = gen_content.split("\n")
        i = 0
        while i < len(gen_lines):
            line = gen_lines[i]
            m = re.match(r"^(class|struct)\s+(\w+)", line.strip())
            if m and m.group(2) in missing_classes:
                # 从 class 声明开始收集直到 }
                block_lines = []
                brace_count = 0
                started = False
                for j in range(i, len(gen_lines)):
                    block_lines.append(gen_lines[j])
                    if "{" in gen_lines[j]:
                        brace_count += gen_lines[j].count("{")
                        started = True
                    if "}" in gen_lines[j]:
                        brace_count -= gen_lines[j].count("}")
                    if started and brace_count == 0:
                        i = j
                        break
                # 也收集后续的 %ConvertToSubClassCode
                for j in range(i + 1, min(i + 5, len(gen_lines))):
                    if gen_lines[j].strip().startswith("%"):
                        block_lines.append(gen_lines[j])
                        i = j
                add_blocks.append("\n".join(block_lines))
            i += 1

        if add_blocks:
            if dry_run:
                print(f"  [APPEND] {filename} (+{len(add_blocks)} clases: "
                      f"{', '.join(missing_classes)})")
            result["appended"].append(filename)
            if not dry_run:
                with open(sip_path, "a", encoding="utf-8", newline="\r\n") as f:
                    f.write("\n// -- Auto-generated additions --\n")
                    for block in add_blocks:
                        f.write(block + "\n\n")
                print(f"  [APPEND] {filename} — 已追加 {len(add_blocks)} 个类")

    # 生成模块 Include 列表
    for filename in generated_files:
        class_name = filename.replace(".sip", "").replace("fbx", "Fbx", 1)
        result["module_includes"].append(filename)

    print(f"\n=== Merge 完成 ===")
    print(f"  新文件: {len(result['new_files'])}")
    print(f"  追加:   {len(result['appended'])}")
    print(f"  跳过:   {len(result['skipped'])}")

    if update_module:
        _update_module_file(sip_dir, result["module_includes"], dry_run)

    return result


def _update_module_file(sip_dir: str, new_includes: List[str], dry_run: bool):
    """将新的 %Include 指令插入 fbx_module.sip。"""
    module_path = os.path.join(sip_dir, "fbx_module.sip")
    if not os.path.isfile(module_path):
        print(f"错误: 模块文件不存在: {module_path}")
        return

    with open(module_path, "r", encoding="utf-8") as f:
        lines = f.readlines()

    # 找到现有的 %Include 列表
    existing_includes = set()
    for line in lines:
        m = re.match(r"%Include\s+(\S+)", line.strip())
        if m:
            existing_includes.add(m.group(1))

    new_additions = [i for i in new_includes
                     if i not in existing_includes and i != "fbx_module.sip"]

    if not new_additions:
        print("  模块: 没有新的 %Include 需要添加")
        return

    if dry_run:
        print(f"  模块: 需要添加 {len(new_additions)} 个 %Include")
        for inc in new_additions:
            print(f"    %Include {inc}")
        return

    # 在第一个 %Include 之前插入新指令（放在现有的标准库 includes 之后）
    insert_pos = 0
    for i, line in enumerate(lines):
        stripped = line.strip()
        if stripped.startswith("%Include") and "fbxtypes.sip" in stripped:
            insert_pos = i + 1
        elif stripped.startswith("%Include") and "fbxnamehandler.sip" in stripped:
            insert_pos = i + 1

    new_lines = []
    for inc in sorted(new_additions):
        new_lines.append(f"%Include {inc}\n")

    lines[insert_pos:insert_pos] = new_lines
    with open(module_path, "w", encoding="utf-8", newline="\r\n") as f:
        f.writelines(lines)

    print(f"  模块: 已添加 {len(new_additions)} 个 %Include 到 {module_path}")


def main():
    parser = argparse.ArgumentParser(description="Merge generated SIP files to sip/")
    parser.add_argument("--generated", "-g", required=True, help="生成文件目录")
    parser.add_argument("--sip-dir", "-s", default="sip/", help="目标 SIP 目录")
    parser.add_argument("--dry-run", "-n", action="store_true", help="仅预览")
    parser.add_argument("--update-module", "-u", action="store_true",
                        help="同时更新 fbx_module.sip 添加 %Include")
    args = parser.parse_args()

    merge_generated_to_sip(
        args.generated, args.sip_dir,
        dry_run=args.dry_run,
        update_module=args.update_module,
    )


if __name__ == "__main__":
    main()
