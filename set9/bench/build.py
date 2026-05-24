#!/usr/bin/env python3
"""Compiles generator and all solves/ binaries into bench/bin/."""

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BIN_DIR = ROOT / "bench" / "bin"
BIN_DIR.mkdir(exist_ok=True)

CXX = "g++"
CXXFLAGS = ["-std=c++17", "-O2"]

targets = [
    (ROOT / "generator" / "main.cpp", BIN_DIR / "generator"),
    (ROOT / "solves" / "A1m_string_merge_sort" / "solution.cpp", BIN_DIR / "A1m"),
    (ROOT / "solves" / "A1q_string_quick_sort" / "solution.cpp",  BIN_DIR / "A1q"),
    (ROOT / "solves" / "A1r_msd_radix_sort" / "solution.cpp",     BIN_DIR / "A1r"),
    (ROOT / "solves" / "A1rq_msd_radix_qs" / "solution.cpp",      BIN_DIR / "A1rq"),
]

ok = True
for src, out in targets:
    cmd = [CXX] + CXXFLAGS + [str(src), "-o", str(out)]
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode != 0:
        print(f"FAILED: {src.name}\n{result.stderr}", file=sys.stderr)
        ok = False
    else:
        print(f"OK: {out.name}")

if not ok:
    sys.exit(1)
