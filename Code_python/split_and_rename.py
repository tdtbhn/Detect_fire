#!/usr/bin/env python3
"""Split files named with keywords close/fire/open into separate folders and rename them.

Usage:
    python split_and_rename.py --src "D:\\Work_Space\\5.Detect_fire\\project_detect_disaster-export\\training" [--dry-run] [--verbose]

This script:
- scans the source directory (non-recursively)
- moves files whose filename contains (case-insensitive) `close`, `fire`, or `open` into subfolders
- renames moved files to the format `<category>_<n><ext>` where n is a sequence number
"""

import argparse
import os
import re
import shutil
from pathlib import Path


KEYWORDS = ("close", "fire", "open")


def categorize_filename(name: str):
    n = name.lower()
    for kw in KEYWORDS:
        if kw in n:
            return kw
    return None


def next_available_name(target_dir: Path, category: str, ext: str) -> str:
    pattern = re.compile(rf'^{re.escape(category)}_(\d+)$', re.IGNORECASE)
    nums = []
    if target_dir.exists():
        for f in target_dir.iterdir():
            if f.is_file():
                stem = f.stem
                m = pattern.match(stem)
                if m:
                    try:
                        nums.append(int(m.group(1)))
                    except ValueError:
                        pass
    next_num = max(nums) + 1 if nums else 1
    candidate = f"{category}_{next_num}{ext}"
    while (target_dir / candidate).exists():
        next_num += 1
        candidate = f"{category}_{next_num}{ext}"
    return candidate


def process(src_dir: Path, dry_run: bool = False, verbose: bool = False):
    if not src_dir.exists():
        raise SystemExit(f"Source directory does not exist: {src_dir}")

    counters = {k: 0 for k in KEYWORDS}
    unmatched = []

    for entry in src_dir.iterdir():
        if not entry.is_file():
            continue

        category = categorize_filename(entry.stem)
        if category is None:
            unmatched.append(entry.name)
            if verbose:
                print(f"Skipping unmatched: {entry.name}")
            continue

        target_dir = src_dir / category
        target_dir.mkdir(parents=True, exist_ok=True)
        new_name = next_available_name(target_dir, category, entry.suffix)
        dest_path = target_dir / new_name

        if dry_run:
            print(f"[DRY-RUN] {entry.name} -> {dest_path}")
        else:
            shutil.move(str(entry), str(dest_path))
            if verbose:
                print(f"Moved: {entry.name} -> {dest_path.name}")

        counters[category] += 1

    # Summary
    print("\nSummary:")
    for k in KEYWORDS:
        print(f"  {k}: {counters[k]} files moved")
    if unmatched:
        print(f"  Skipped (not matched): {len(unmatched)} files")


def main():
    # default_src = r"D:\\Work_Space\\5.Detect_fire\\project_detect_disaster-export\\training"
    default_src = r"D:\\Work_Space\\5.Detect_fire\\project_detect_disaster-export\\testing"
    parser = argparse.ArgumentParser(
        description="Split files into close/fire/open folders and rename them to category_N.ext"
    )
    parser.add_argument("--src", "-s", default=default_src, help="Source training directory")
    parser.add_argument("--dry-run", action="store_true", help="Show actions without moving files")
    parser.add_argument("--verbose", "-v", action="store_true", help="Verbose output")
    args = parser.parse_args()

    src = Path(args.src)
    process(src, dry_run=args.dry_run, verbose=args.verbose)


if __name__ == "__main__":
    main()
