import os
import sys
import pandas as pd
import matplotlib.pyplot as plt


def main(path: str = "results.csv", outdir: str = "plots") -> None:
    os.makedirs(outdir, exist_ok=True)
    df = pd.read_csv(path)
    for dataset, sub in df.groupby("dataset"):
        for metric, ylabel, fname_suffix in (
            ("time_us", "Time, microseconds", "time"),
            ("char_cmp", "Character comparisons", "cmp"),
        ):
            plt.figure(figsize=(9, 6))
            for algo, sub2 in sub.groupby("algorithm"):
                sub2 = sub2.sort_values("n")
                plt.plot(sub2["n"], sub2[metric], marker="o", label=algo)
            plt.xlabel("Array size, n")
            plt.ylabel(ylabel)
            plt.title(f"{dataset}: {ylabel}")
            plt.grid(True, alpha=0.3)
            plt.legend()
            plt.tight_layout()
            out = os.path.join(outdir, f"{dataset}_{fname_suffix}.png")
            plt.savefig(out, dpi=130)
            plt.close()
            print("wrote", out)


if __name__ == "__main__":
    p = sys.argv[1] if len(sys.argv) > 1 else "results.csv"
    main(p)
