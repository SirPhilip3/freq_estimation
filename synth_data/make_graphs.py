"""Readable figures for the sketch benchmark.

Usage:  python make_graphs.py
Reads results_2wiseCS.txt (same format as before) and writes PNG and SVG
files in ./figures. If the CSV datasets are in ./graphs, it also computes
the statistics of the streams (length, distinct keys) and uses them for
the relative-error figure.
"""
import json
import math
import re
from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np
import pandas as pd
from matplotlib.colors import LogNorm
from matplotlib.lines import Line2D

# ----------------------------------------------------------------- settings
EPSILON = 0.0005
DEFAULT_STREAM_LENGTH = 10_000_000
# Stream lengths that differ from the default (the DDoS value is derived from
# the "allowed" error printed by the benchmark: 6397.314 / 0.0005).
STREAM_LENGTH = {"ddos": 12_794_628}
INCLUDE_DDOS = True

RESULTS_CANDIDATES = [
    Path("results_10runs.txt"),
    Path("synth_data/results/results_10runs.txt"),
    Path("results_2wiseCS_v2.txt"),
    Path("synth_data/results/results_2wiseCS_v2.txt"),
]
CSV_DIR = Path("synth_data/datasets/ip_csv_data")
OUT_DIR = Path("figures/figures_v3_averaged")

# Datasets from the most to the least skewed (change it if your ordering differs).
DATASET_ORDER = ["zipf", "heavy90", "heavy50", "bimodal", "uniform_100k", "uniform_500k"]
DATASET_LABELS = {
    "zipf": "Zipf", "heavy90": "Heavy 90%", "heavy50": "Heavy 50%",
    "bimodal": "Bimodal", "uniform_100k": "Uniform 100k",
    "uniform_500k": "Uniform 500k", "ddos": "DDoS",
}

SKETCH_ORDER = ["Misra-Gries", "Count-Min", "Count-Min (Conservative)", "Count-Sketch"]
SKETCH_SHORT = {"Misra-Gries": "MG", "Count-Min": "CM",
                "Count-Min (Conservative)": "CMU", "Count-Sketch": "CS"}
# Okabe-Ito colour-blind-safe palette, the same colour for a sketch in every figure.
SKETCH_COLORS = {"Misra-Gries": "#0072B2", "Count-Min": "#E69F00",
                 "Count-Min (Conservative)": "#009E73", "Count-Sketch": "#CC79A7"}
SKETCH_MARKERS = {"Misra-Gries": "o", "Count-Min": "s",
                  "Count-Min (Conservative)": "^", "Count-Sketch": "D"}

# Output of the benchmark on the DDoS file:
# (sketch, insertion ms, MAE, RMSE, max AE, estimation ms)
# DDOS_RECORDS = [
#     ("Misra-Gries", 8120.025, 32.100, 102.048, 590, 61.729),
#     ("Count-Min", 10698.063, 42.630, 50.933, 397, 20.100),
#     ("Count-Min (Conservative)", 10701.652, 18.980, 23.012, 225, 19.060),
#     ("Count-Sketch", 35940.502, 0.0, 0.0, 0, 181.825),
# ]

DDOS_RECORDS = [
    ("Misra-Gries", 220.967, 32.062, 101.897, 589, 0.775),
    ("Count-Min", 806.479, 42.630, 50.933, 397, 2.133),
    ("Count-Min (Conservative)", 943.657, 18.980, 23.012, 225, 2.039),
    ("Count-Sketch", 1658.345, 0.000, 0.000, 0, 30.791),
]


plt.rcParams.update({
    "figure.dpi": 110, "font.size": 10, "axes.titlesize": 11,
    "axes.spines.top": False, "axes.spines.right": False,
})


# ------------------------------------------------------------------ loading
def load_results():
    path = next((p for p in RESULTS_CANDIDATES if p.exists()), None)
    if path is None:
        raise FileNotFoundError("results file not found")

    dataset_pattern = re.compile(
        r"< (?:graphs/([^\s]+)\.csv|ddos)"
        r"(?: \(run \d+/\d+\))?"
    )
    metric_pattern = re.compile(
        r"^(.*?): Insertion Time \(ms\): ([\d.]+), MAE: ([\d.]+), "
        r"RMSE: ([\d.]+), Max AE: ([\d.]+), Estimation Time \(ms\): ([\d.]+)"
    )
    records, current = [], None
    for line in path.read_text().splitlines():
        m = dataset_pattern.search(line)
        if m:
            current = m.group(1) or "ddos"
        m = metric_pattern.match(line)
        if m and current:
            sketch, ins, mae, rmse, max_ae, est = m.groups()
            records.append((current, sketch, float(ins), float(mae),
                            float(rmse), float(max_ae), float(est)))
    if INCLUDE_DDOS and "ddos" not in {record[0] for record in records}:
        records += [("ddos", *r) for r in DDOS_RECORDS]

    df = pd.DataFrame(records, columns=["dataset", "sketch", "insertion_ms",
                                        "mae", "rmse", "max_ae", "estimation_ms"])
    raw_df = df.copy()
    if not df.empty:
        df = (
            df.groupby(["dataset", "sketch"], as_index=False)
              .agg({
                  "insertion_ms": "median",
                  "mae": "median",
                  "rmse": "median",
                  "max_ae": "median",
                  "estimation_ms": "median",
              })
        )

    present = set(df["dataset"])
    order = [d for d in DATASET_ORDER if d in present]
    order += [d for d in sorted(present) if d not in order]
    return df, raw_df, order


def load_dataset_stats(datasets):
    """Length, distinct keys and l2 norm of each stream (cached in a JSON file)."""
    OUT_DIR.mkdir(exist_ok=True)
    cache = OUT_DIR / "dataset_stats.json"
    stats = json.loads(cache.read_text()) if cache.exists() else {}
    for ds in datasets:
        path = CSV_DIR / f"{ds}.csv"
        if ds in stats or not path.exists():
            continue
        counts = pd.read_csv(path, usecols=[2]).iloc[:, 0].value_counts()
        f = counts.to_numpy(dtype=float)
        stats[ds] = {"m": int(f.sum()), "distinct": int(len(f)),
                     "l2": float(np.sqrt((f ** 2).sum())), "top": int(f.max())}
    cache.write_text(json.dumps(stats, indent=2))
    return stats


def stream_length(ds, stats):
    return stats.get(ds, {}).get("m", STREAM_LENGTH.get(ds, DEFAULT_STREAM_LENGTH))


def table(df, metric, datasets):
    return (df.pivot(index="dataset", columns="sketch", values=metric)
              .reindex(index=datasets, columns=SKETCH_ORDER))


def labels(datasets):
    return [DATASET_LABELS.get(d, d) for d in datasets]


def save(fig, name):
    OUT_DIR.mkdir(exist_ok=True)
    for ext in ("png", "svg"):
        fig.savefig(OUT_DIR / f"{name}.{ext}", dpi=200, bbox_inches="tight")
    print("saved", OUT_DIR / f"{name}.png")


def sketch_legend(ax_or_fig, sketches=None, **kwargs):
    handles = [Line2D([0], [0], marker=SKETCH_MARKERS[s], linestyle="None",
                      color=SKETCH_COLORS[s], markersize=8, label=s)
               for s in (sketches or SKETCH_ORDER)]
    return ax_or_fig.legend(handles=handles, frameon=False, **kwargs)


# ---------------------------------------------------------------- figure 1
def fmt(v):
    if v == 0:
        return "0"
    if v >= 100:
        return f"{v:,.0f}"
    if v >= 10:
        return f"{v:.1f}"
    return f"{v:.2f}"


def draw_heatmap(ax, tab, title, show_rows):
    values = tab.to_numpy(dtype=float)
    positive = values[values > 0]
    norm = LogNorm(vmin=positive.min(), vmax=positive.max())
    cmap = plt.get_cmap("YlOrRd").copy()
    cmap.set_bad("#e6e6e6")  # zero values (the log scale cannot draw them)
    ax.imshow(np.ma.masked_less_equal(values, 0), cmap=cmap, norm=norm, aspect="auto")
    for i in range(values.shape[0]):
        for j in range(values.shape[1]):
            v = values[i, j]
            dark = v > 0 and norm(v) > 0.62
            ax.text(j, i, fmt(v), ha="center", va="center", fontsize=9,
                    color="white" if dark else "black")
    ax.set_xticks(range(len(SKETCH_ORDER)))
    ax.set_xticklabels([SKETCH_SHORT[s] for s in SKETCH_ORDER])
    ax.set_yticks(range(len(tab.index)))
    ax.set_yticklabels(labels(tab.index) if show_rows else [])
    ax.xaxis.tick_top()
    ax.set_title(title, pad=28)
    for spine in ax.spines.values():
        spine.set_visible(False)
    ax.tick_params(length=0)


def fig_accuracy_heatmap(df, datasets):
    metrics = [("mae", "Mean absolute error"), ("rmse", "Root mean squared error"),
               ("max_ae", "Maximum absolute error")]
    fig, axes = plt.subplots(1, 3, figsize=(14, 0.55 * len(datasets) + 2.2))
    for k, (ax, (metric, title)) in enumerate(zip(axes, metrics)):
        draw_heatmap(ax, table(df, metric, datasets), title, show_rows=(k == 0))
    fig.text(0.5, -0.02, "Darker = larger error (log colour scale). Grey = exactly zero. "
             "MG: Misra-Gries, CM: Count-Min, CMU: Count-Min with Conservative Updates, "
             "CS: Count-Sketch.", ha="center", fontsize=8.5)
    fig.tight_layout()
    save(fig, "accuracy_heatmap")


# ---------------------------------------------------------------- figure 2
# def fig_error_vs_bound(df, datasets, stats):
#     sketches = ["Misra-Gries", "Count-Min", "Count-Min (Conservative)"]
#     fig, ax = plt.subplots(figsize=(8, 0.6 * len(datasets) + 1.8))
#     for i, ds in enumerate(datasets):
#         bound = EPSILON * stream_length(ds, stats)
#         for k, sketch in enumerate(sketches):
#             row = df[(df.dataset == ds) & (df.sketch == sketch)]
#             if row.empty:
#                 continue
#             ax.scatter(row.max_ae.iloc[0] / bound, i + (k - 1) * 0.2, s=70,
#                        color=SKETCH_COLORS[sketch], marker=SKETCH_MARKERS[sketch],
#                        edgecolor="black", linewidth=0.5, zorder=3)
#     ax.axvline(1, color="black", linestyle="--", linewidth=1)
#     ax.annotate("guaranteed bound", (1, len(datasets) - 0.45), ha="right",
#                 va="center", fontsize=8.5, xytext=(-4, 0), textcoords="offset points")
#     ax.set_xscale("log")
#     ax.set_yticks(range(len(datasets)))
#     ax.set_yticklabels(labels(datasets))
#     ax.set_ylim(len(datasets) - 0.3, -0.7)
#     ax.set_xlabel(r"Maximum error / ($\epsilon\,m$)   (log scale, lower is better)")
#     ax.set_title("How much of the guaranteed bound is used")
#     ax.grid(axis="x", which="both", alpha=0.3)
#     sketch_legend(fig, sketches=sketches, loc="lower center", ncol=3,
#                   bbox_to_anchor=(0.5, -0.08))
#     fig.text(0.5, -0.13, "Count-Sketch is not shown: its error is zero on these datasets.",
#              ha="center", fontsize=8.5)
#     save(fig, "error_vs_bound")

def fig_error_vs_bound(df, datasets, stats):
    # sketches = SKETCH_ORDER
    sketches = ["Misra-Gries", "Count-Min", "Count-Min (Conservative)"]
    positive_errors = df["max_ae"][df["max_ae"] > 0]
    floor = positive_errors.min() / 3 if not positive_errors.empty else 1

    fig, ax = plt.subplots(figsize=(8, 0.6 * len(datasets) + 1.8))
    for i, ds in enumerate(datasets):
        bound = EPSILON * stream_length(ds, stats)
        for k, sketch in enumerate(sketches):
            row = df[(df.dataset == ds) & (df.sketch == sketch)]
            if row.empty:
                continue

            error = row.max_ae.iloc[0]
            plotted_error = floor if error == 0 else error

            ax.scatter(
                plotted_error / bound,
                i + (k - 1.5) * 0.2,
                s=70,
                color=SKETCH_COLORS[sketch],
                marker=SKETCH_MARKERS[sketch],
                edgecolor="black",
                linewidth=0.5,
                zorder=3,
            )

            if error == 0:
                ax.annotate(
                    "0",
                    (plotted_error / bound, i + (k - 1.5) * 0.2),
                    xytext=(5, 0),
                    textcoords="offset points",
                    va="center",
                    fontsize=8,
                )

    for i in range(len(datasets) - 1):
        ax.axhline(i + 0.5, color="#d9d9d9", linewidth=0.8, zorder=0)

    ax.axvline(1, color="black", linestyle="--", linewidth=1)
    ax.annotate(
        "guaranteed bound",
        (1, len(datasets) - 0.45),
        ha="right",
        va="center",
        fontsize=8.5,
        xytext=(-4, 0),
        textcoords="offset points",
    )
    ax.set_xscale("log")
    ax.set_yticks(range(len(datasets)))
    ax.set_yticklabels(labels(datasets))
    ax.set_ylim(len(datasets) - 0.3, -0.7)
    ax.set_xlabel(
        r"Maximum error / ($\epsilon\,m$)   (log scale, lower is better)"
    )
    ax.set_title("How much of the guaranteed bound is used")
    ax.grid(axis="x", which="both", alpha=0.3)
    sketch_legend(fig, sketches=sketches, loc="lower center", ncol=4,
                  bbox_to_anchor=(0.5, -0.08))
    fig.text(0.5, -0.13, "Count-Sketch is not shown: its error is zero on these datasets.",
            ha="center", fontsize=8.5)
    save(fig, "error_vs_bound")


# ---------------------------------------------------------------- figure 3
# def fig_relative_error(df, datasets, stats):
#     usable = [d for d in datasets if d in stats]
#     if not usable:
#         print("skipped relative_error: CSV files not found in", CSV_DIR)
#         return
#     sketches = ["Misra-Gries", "Count-Min", "Count-Min (Conservative)"]
#     fig, ax = plt.subplots(figsize=(8, 0.6 * len(usable) + 1.8))
#     for i, ds in enumerate(usable):
#         mean_freq = stats[ds]["m"] / stats[ds]["distinct"]
#         for k, sketch in enumerate(sketches):
#             mae = df[(df.dataset == ds) & (df.sketch == sketch)].mae.iloc[0]
#             ax.scatter(mae / mean_freq, i + (k - 1) * 0.2, s=70,
#                        color=SKETCH_COLORS[sketch], marker=SKETCH_MARKERS[sketch],
#                        edgecolor="black", linewidth=0.5, zorder=3)
#     ax.axvline(1, color="black", linestyle="--", linewidth=1)
#     ax.set_xscale("log")
#     ax.set_yticks(range(len(usable)))
#     ax.set_yticklabels(labels(usable))
#     ax.set_ylim(len(usable) - 0.3, -0.7)
#     ax.set_xlabel("MAE / mean frequency of a key   (log scale, lower is better)")
#     ax.set_title("Relative error (dashed line: error as large as the typical key)")
#     ax.grid(axis="x", which="both", alpha=0.3)
#     sketch_legend(fig, sketches=sketches, loc="lower center", ncol=3,
#                   bbox_to_anchor=(0.5, -0.08))
#     fig.text(0.5, -0.13, "Count-Sketch is not shown: its error is zero on these datasets.",
#              ha="center", fontsize=8.5)
#     save(fig, "relative_error")

def fig_relative_error(df, datasets, stats):
    usable = [d for d in datasets if d in stats]
    if not usable:
        print("skipped relative_error: CSV files not found in", CSV_DIR)
        return

    # sketches = SKETCH_ORDER
    sketches = ["Misra-Gries", "Count-Min", "Count-Min (Conservative)"]
    fig, ax = plt.subplots(figsize=(8, 0.6 * len(usable) + 1.8))

    relative_errors = []
    for ds in usable:
        mean_freq = stats[ds]["m"] / stats[ds]["distinct"]
        for sketch in sketches:
            row = df[(df.dataset == ds) & (df.sketch == sketch)]
            if not row.empty:
                relative_errors.append(row.mae.iloc[0] / mean_freq)

    positive_errors = [error for error in relative_errors if error > 0]
    floor = min(positive_errors) / 3 if positive_errors else 1

    for i, ds in enumerate(usable):
        mean_freq = stats[ds]["m"] / stats[ds]["distinct"]

        for k, sketch in enumerate(sketches):
            row = df[(df.dataset == ds) & (df.sketch == sketch)]
            if row.empty:
                continue

            relative_error = row.mae.iloc[0] / mean_freq
            plotted_error = floor if relative_error == 0 else relative_error

            ax.scatter(
                plotted_error,
                i + (k - 1.5) * 0.2,
                s=70,
                color=SKETCH_COLORS[sketch],
                marker=SKETCH_MARKERS[sketch],
                edgecolor="black",
                linewidth=0.5,
                zorder=3,
            )

            if relative_error == 0:
                ax.annotate(
                    "0",
                    (plotted_error, i + (k - 1.5) * 0.2),
                    xytext=(5, 0),
                    textcoords="offset points",
                    va="center",
                    fontsize=8,
                )

    for i in range(len(usable) - 1):
        ax.axhline(i + 0.5, color="#d9d9d9", linewidth=0.8, zorder=0)

    ax.axvline(1, color="black", linestyle="--", linewidth=1)
    ax.set_xscale("log")
    ax.set_yticks(range(len(usable)))
    ax.set_yticklabels(labels(usable))
    ax.set_ylim(len(usable) - 0.3, -0.7)
    ax.set_xlabel("MAE / mean frequency of a key   (log scale, lower is better)")
    ax.set_title("Relative error (dashed line: error as large as the typical key)")
    ax.grid(axis="x", which="both", alpha=0.3)
    sketch_legend(fig, sketches=sketches, loc="lower center", ncol=4,
                  bbox_to_anchor=(0.5, -0.08))
    fig.text(0.5, -0.13, "Count-Sketch is not shown: its error is zero on these datasets.",
            ha="center", fontsize=8.5)
    save(fig, "relative_error")

# ---------------------------------------------------------------- figure 4
def grouped_barh(ax, tab, lower, upper, datasets, value_fmt):
    height = 0.2
    for k, sketch in enumerate(SKETCH_ORDER):
        ys = np.arange(len(datasets)) + (k - 1.5) * height
        vals = tab[sketch].to_numpy(dtype=float)
        lows = lower[sketch].to_numpy(dtype=float)
        highs = upper[sketch].to_numpy(dtype=float)
        errors = np.vstack((vals - lows, highs - vals))
        ax.barh(
            ys,
            vals,
            height=height * 0.9,
            color=SKETCH_COLORS[sketch],
            xerr=errors,
            error_kw={"ecolor": "black", "elinewidth": 1, "capsize": 3},
        )
        # for y, v in zip(ys, vals):
        #     ax.text(v, y, " " + value_fmt(v), va="center", fontsize=7.5)
        for y, v in zip(ys, vals):
            ax.annotate(
                value_fmt(v),
                xy=(v, y),
                xytext=(5, 0),
                textcoords="offset points",
                ha="left",
                va="center",
                fontsize=9,
                clip_on=False,
                bbox={
                    "facecolor": "white",
                    "edgecolor": "none",
                    "alpha": 0.75,
                    "pad": 0.5,
                },
            )
    ax.set_yticks(range(len(datasets)))
    ax.set_yticklabels(labels(datasets))
    ax.invert_yaxis()
    ax.grid(axis="x", alpha=0.3)


def performance_tables(df, metric, datasets, stats=None):
    values = df[df["dataset"].isin(datasets)].copy()
    if metric == "throughput":
        values["value"] = values.apply(
            lambda row: stream_length(row["dataset"], stats)
            / (row["insertion_ms"] / 1000)
            / 1e6,
            axis=1,
        )
    else:
        values["value"] = values[metric]

    grouped = values.groupby(["dataset", "sketch"])["value"]
    summary = grouped.agg(
        median="median",
        q10=lambda column: column.quantile(0.10),
        q90=lambda column: column.quantile(0.90),
    )

    def make_table(column):
        return (
            summary[column]
            .unstack("sketch")
            .reindex(index=datasets, columns=SKETCH_ORDER)
        )

    return make_table("median"), make_table("q10"), make_table("q90")


def fig_performance(raw_df, datasets, stats):
    throughput, throughput_q10, throughput_q90 = performance_tables(
        raw_df, "throughput", datasets, stats
    )
    estimation, estimation_q10, estimation_q90 = performance_tables(
        raw_df, "estimation_ms", datasets
    )

    # fig, axes = plt.subplots(1, 2, figsize=(13, 0.9 * len(datasets) + 1.8))
    fig, axes = plt.subplots(
        1,
        2,
        figsize=(16, 0.95 * len(datasets) + 2.2),
        gridspec_kw={"wspace": 0.28},
    )
    grouped_barh(
        axes[0], throughput, throughput_q10, throughput_q90,
        datasets, lambda v: f"{v:.2f}"
    )
    axes[0].set_xlabel("Million items per second   (higher is better)")
    axes[0].set_title("Insertion throughput (median, 10th–90th percentile)")
    # axes[0].set_xlim(0, throughput.max().max() * 1.15)
    axes[0].set_xlim(0, throughput.max().max() * 1.25)

    grouped_barh(
        axes[1], estimation, estimation_q10, estimation_q90,
        datasets, lambda v: f"{v:,.0f}"
    )
    axes[1].set_xscale("log")
    axes[1].set_xlabel("Total time to query all distinct keys (ms, log scale)")
    axes[1].set_title("Estimation time (median, 10th–90th percentile)")
    axes[1].set_yticklabels([])
    # axes[1].set_xlim(right=estimation.max().max() * 4)
    axes[1].set_xlim(right=estimation.max().max() * 5)

    sketch_legend(fig, loc="lower center", ncol=4, bbox_to_anchor=(0.5, -0.06))
    fig.tight_layout()
    save(fig, "performance")


# ---------------------------------------------------------------- figure 5
# (dx, dy, alignment) of the label of each sketch, in points, to avoid overlaps
LABEL_OFFSETS = {"Misra-Gries": (-8, -13, "right"), "Count-Min": (7, 5, "left"),
                 "Count-Min (Conservative)": (7, -13, "left"),
                 "Count-Sketch": (7, 5, "left")}


def fig_tradeoff(df, datasets):
    cols = 3
    rows = math.ceil(len(datasets) / cols)
    fig, axes = plt.subplots(rows, cols, figsize=(4.6 * cols, 3.6 * rows),
                             sharex=True, sharey=True, squeeze=False)

    x_all = df.insertion_ms / 1000
    positive = df.mae[df.mae > 0]
    floor = positive.min() / 3          # where the zero-error points are drawn
    ylim = (floor / 2, positive.max() * 2.5)

    for ax, ds in zip(axes.flat, datasets):
        for sketch in SKETCH_ORDER:
            row = df[(df.dataset == ds) & (df.sketch == sketch)]
            if row.empty:
                continue
            x, y = row.insertion_ms.iloc[0] / 1000, row.mae.iloc[0]
            zero = y == 0
            ax.scatter(x, floor if zero else y, s=80, color=SKETCH_COLORS[sketch],
                       marker=SKETCH_MARKERS[sketch], edgecolor="black",
                       linewidth=0.5, zorder=3)
            dx, dy, ha = LABEL_OFFSETS[sketch]
            ax.annotate(SKETCH_SHORT[sketch] + (" (MAE = 0)" if zero else ""),
                        (x, floor if zero else y), textcoords="offset points",
                        xytext=(dx, dy), ha=ha, fontsize=8.5)
        ax.axhline(floor, color="grey", linestyle=":", linewidth=1)
        ax.set_xscale("log")
        ax.set_yscale("log")
        ax.set_ylim(*ylim)
        ax.set_xlim(x_all.min() / 1.6, x_all.max() * 2.2)
        ax.set_title(DATASET_LABELS.get(ds, ds))
        ax.grid(True, which="major", alpha=0.3)
    for ax in axes.flat[len(datasets):]:
        ax.set_visible(False)
    for ax in axes.flat[:len(datasets)]:
        ax.set_xlabel("Insertion time (s)")
        ax.tick_params(labelbottom=True)
    for ax in axes[:, 0]:
        ax.set_ylabel("MAE")
    fig.suptitle("Accuracy against insertion time (bottom-left is better; "
                 "dotted line: zero error)", fontsize=12)
    sketch_legend(fig, loc="lower center", ncol=4, bbox_to_anchor=(0.5, -0.03))
    fig.tight_layout()
    save(fig, "tradeoff")


# --------------------------------------------------------------------- main
def main():
    df, raw_df, datasets = load_results()
    stats = load_dataset_stats(datasets)
    fig_accuracy_heatmap(df, datasets)
    fig_error_vs_bound(df, datasets, stats)
    fig_relative_error(df, datasets, stats)
    fig_performance(raw_df, datasets, stats)
    fig_tradeoff(df, datasets)
    plt.show()


if __name__ == "__main__":
    main()
