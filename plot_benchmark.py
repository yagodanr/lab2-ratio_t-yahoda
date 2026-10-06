#!/usr/bin/env python3
"""Plot mean SIMD/scalar benchmark timings and sample variance."""

import argparse
import csv
import math
from pathlib import Path
import statistics


def load_timings(path, test):
    timings = {"scalar": [], "simd": []}
    with path.open(newline="", encoding="utf-8-sig") as source:
        for line, row in enumerate(csv.reader(source), start=1):
            if not row or row[0].strip() == "test":
                continue
            if len(row) != 6:
                raise ValueError(f"{path}:{line}: expected six CSV columns")
            name, implementation, _, iterations, total_ns, _ = row
            implementation = implementation.strip().lower()
            if name.strip() != test or implementation not in timings:
                continue
            count = int(iterations)
            elapsed = float(total_ns)
            if count <= 0 or not math.isfinite(elapsed) or elapsed < 0:
                raise ValueError(f"{path}:{line}: invalid timing or iteration count")
            timings[implementation].append(elapsed / count)
    for implementation, samples in timings.items():
        if len(samples) < 2:
            raise ValueError(f"Need at least two {implementation} runs for {test}")
    return timings


def main():
    root = Path(__file__).resolve().parent
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv", nargs="?", type=Path,
                        default=root / "log/ratio_multiplication.csv")
    parser.add_argument("--test", default="multiplication")
    parser.add_argument("--output", type=Path,
                        default=root / "log/ratio_multiplication.png")
    parser.add_argument("--show", action="store_true", help="Also open a plot window")
    args = parser.parse_args()
    try:
        timings = load_timings(args.csv, args.test)
    except (OSError, ValueError) as error:
        parser.error(str(error))

    import matplotlib
    if not args.show:
        matplotlib.use("Agg")
    import matplotlib.pyplot as plt

    implementations = ["scalar", "simd"]
    means = [statistics.mean(timings[key]) for key in implementations]
    variances = [statistics.variance(timings[key]) for key in implementations]
    deviations = [math.sqrt(value) for value in variances]

    fig, ax = plt.subplots(figsize=(8, 6), layout="constrained")
    bars = ax.bar(["Basic (scalar)", "SIMD"], means, yerr=deviations,
                  capsize=8, color=["#4c78a8", "#f58518"], width=0.55)
    for bar, key, mean, variance, deviation in zip(
            bars, implementations, means, variances, deviations):
        ax.annotate(f"Mean: {mean:.2f} ns\nVariance: {variance:.2f} ns²\n"
                    f"n = {len(timings[key])}",
                    (bar.get_x() + bar.get_width() / 2, mean + deviation),
                    xytext=(0, 10), textcoords="offset points", ha="center")
        print(f"{key}: n={len(timings[key])}, mean={mean:.4f} ns/call, "
              f"sample variance={variance:.4f} ns², stddev={deviation:.4f} ns")
    ax.set_ylabel("Mean time per multiplication (ns/call)")
    ax.set_title(f"{args.test.capitalize()}: basic vs SIMD\n"
                 "Error bars: ±1 sample standard deviation")
    ax.set_ylim(0, max(m + s for m, s in zip(means, deviations)) * 1.35)
    ax.set_axisbelow(True)
    ax.yaxis.grid(True, alpha=0.25)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(args.output, dpi=180)
    print(f"Saved plot to {args.output}")
    if args.show:
        plt.show()
    plt.close(fig)


if __name__ == "__main__":
    main()
