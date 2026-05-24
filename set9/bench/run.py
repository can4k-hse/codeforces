#!/usr/bin/env python3
"""
Generates datasets via generator binary, runs all sort binaries,
measures time and comparisons, writes results/results.csv.
"""

import subprocess
import csv
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BIN_DIR = ROOT / "bench" / "bin"
RESULTS_DIR = ROOT / "results"
RESULTS_DIR.mkdir(exist_ok=True)
CSV_PATH = RESULTS_DIR / "results.csv"

GENERATOR = BIN_DIR / "generator"
ALGOS = {
    "stringMS":    BIN_DIR / "A1m",
    "ternaryQS":   BIN_DIR / "A1q",
    "msdRadix":    BIN_DIR / "A1r",
    "msdRadix+QS": BIN_DIR / "A1rq",
}

DATASETS = ["random", "reverseSorted", "almostSorted", "commonPrefix"]
MAX_SIZE = 3000
STEP = 100
SEED = 67
RUNS = 5

def generate_dataset(ds_type, size):
    result = subprocess.run(
        [str(GENERATOR), ds_type, str(size), str(SEED)],
        capture_output=True, text=True, check=True
    )
    return result.stdout

def run_algo(binary, input_data):
    times = []
    comparisons = 0
    for _ in range(RUNS):
        proc = subprocess.run(
            [str(binary)],
            input=input_data, capture_output=True, text=True
        )
        parts = proc.stderr.strip().split()
        time_us = float(parts[0])
        comparisons = int(parts[1])
        times.append(time_us)
    avg_time = sum(times) / len(times)
    return avg_time, comparisons

def slice_input(full_input, size):
    lines = full_input.splitlines()
    return str(size) + "\n" + "\n".join(lines[1:size + 1]) + "\n"

def main():
    for path in ALGOS.values():
        if not path.exists():
            print(f"Binary not found: {path}. Run bench/build.py first.", file=sys.stderr)
            sys.exit(1)

    sizes = list(range(STEP, MAX_SIZE + 1, STEP))

    with open(CSV_PATH, "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(["algorithm", "dataset", "size", "time_us", "comparisons"])

        for ds in DATASETS:
            print(f"Dataset: {ds}")
            full_input = generate_dataset(ds, MAX_SIZE)

            for size in sizes:
                input_data = slice_input(full_input, size)

                for algo_name, binary in ALGOS.items():
                    avg_time, comparisons = run_algo(binary, input_data)
                    writer.writerow([algo_name, ds, size, f"{avg_time:.2f}", comparisons])

                if size % 500 == 0:
                    print(f"  n={size} done")

    print(f"\nResults written to {CSV_PATH}")

if __name__ == "__main__":
    main()
