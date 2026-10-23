"""Generate figures for the raw integer synthetic datasets.

Run this script from the repository root or from ``synth_data``:

    python3 synth_data/make_graphs_raw.py

The benchmark results file is intentionally fixed to
``synth_data/results/results_10runs_raw.txt``. Raw datasets are expected in
``synth_data/datasets/raw_data`` and contain one integer key per line.
"""

import re
from pathlib import Path
import json

import pandas as pd

import make_graphs as graphs


SCRIPT_DIR = Path(__file__).resolve().parent
STATS_FILE = SCRIPT_DIR / "datasets" / "dataset_stats.json"
RESULTS_FILE = SCRIPT_DIR / "results" / "results_10runs_raw.txt"
RAW_DATA_DIR = SCRIPT_DIR / "datasets" / "raw_data"
OUT_DIR = SCRIPT_DIR / "figures_raw_v2"

graphs.OUT_DIR = OUT_DIR
graphs.CSV_DIR = RAW_DATA_DIR
graphs.INCLUDE_DDOS = True


def load_results():
    if not RESULTS_FILE.is_file():
        raise FileNotFoundError(f"results file not found: {RESULTS_FILE}")

    dataset_pattern = re.compile(
        r"< .*?(?:(?P<dataset>[^/\s]+)\.dat|(?P<ddos>ddos))"
        r"(?: \(run \d+/\d+\))?"
    )
    metric_pattern = re.compile(
        r"^(.*?): Insertion Time \(ms\): ([\d.]+), MAE: ([\d.]+), "
        r"RMSE: ([\d.]+), Max AE: ([\d.]+), Estimation Time \(ms\): ([\d.]+)"
    )

    records = []
    current = None
    for line in RESULTS_FILE.read_text().splitlines():
        dataset_match = dataset_pattern.search(line)
        if dataset_match:
            if dataset_match.group('dataset'):
                current = Path(dataset_match.group('dataset')).stem
            elif dataset_match.group('ddos'):
                current = 'ddos'

        metric_match = metric_pattern.match(line)
        if metric_match and current:
            sketch, insertion, mae, rmse, max_ae, estimation = metric_match.groups()
            records.append(
                (
                    current,
                    sketch,
                    float(insertion),
                    float(mae),
                    float(rmse),
                    float(max_ae),
                    float(estimation),
                )
            )

    if not records:
        raise ValueError(f"no benchmark records found in {RESULTS_FILE}")

    frame = pd.DataFrame(
        records,
        columns=[
            "dataset",
            "sketch",
            "insertion_ms",
            "mae",
            "rmse",
            "max_ae",
            "estimation_ms",
        ],
    )
    raw_frame = frame.copy()
    median_frame = (
        frame.groupby(["dataset", "sketch"], as_index=False)
        .agg(
            {
                "insertion_ms": "median",
                "mae": "median",
                "rmse": "median",
                "max_ae": "median",
                "estimation_ms": "median",
            }
        )
    )

    present = set(median_frame["dataset"])
    order = [dataset for dataset in graphs.DATASET_ORDER if dataset in present]
    order += sorted(present - set(order))
    return median_frame, raw_frame, order


def load_dataset_stats(datasets):
    """Load stream statistics from one-integer-per-line raw datasets."""
    stats = json.loads(STATS_FILE.read_text())
    missing = [dataset for dataset in datasets if dataset not in stats]
    if missing:
        raise KeyError(f"Missing precomputed statistics: {missing}")
    return {dataset: stats[dataset] for dataset in datasets}


def main():
    graphs.load_results = load_results
    graphs.load_dataset_stats = load_dataset_stats

    frame, raw_frame, datasets = load_results()
    stats = load_dataset_stats(datasets)
    graphs.fig_accuracy_heatmap(frame, datasets)
    graphs.fig_error_vs_bound(frame, datasets, stats)
    graphs.fig_relative_error(frame, datasets, stats)
    graphs.fig_performance(raw_frame, datasets, stats)
    graphs.fig_tradeoff(frame, datasets)


if __name__ == "__main__":
    main()
