#!/usr/bin/env bash

set -euo pipefail

# Run the benchmark executable for every CSV file in graphs/ and write the
# combined output to graphs/results.txt.

usage() {
    cat <<'EOF'
Usage: ./run_benchmarks.sh

Run the benchmark executable for every raw .dat file in
synth_data/datasets/raw_data/ and write the combined output to
synth_data/results/results_10runs_raw.txt.

Environment variables:
  BENCHMARK     Benchmark executable (default: ./benchmark)
  DATA_DIR      Dataset directory (default: ./synth_data/datasets/raw_data)
  RESULTS_FILE  Output file (default: ./synth_data/results/results_10runs_raw.txt)
EOF
}

if [[ "${1:-}" == "-h" || "${1:-}" == "--help" ]]; then
    usage
    exit 0
fi

if (( $# > 0 )); then
    printf 'Error: unexpected argument: %s\n\n' "$1" >&2
    usage >&2
    exit 2
fi

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"

# Change these paths directly when needed.
benchmark="${script_dir}/benchmark"
benchmark_ddos="${script_dir}/benchmark_ddos_csv_format"

data_dir="${script_dir}/synth_data/datasets/raw_data"
ddos_archive="${script_dir}/final_dataset.csv.zip"
output="${script_dir}/synth_data/results/results_10runs_raw_constRAM.txt"
RUNS="${RUNS:-10}"

if [[ ! -x "$benchmark" ]]; then
    printf 'Error: benchmark executable not found or not executable: %s\n' \
        "$benchmark" >&2
    exit 1
fi

if [[ ! -x "$benchmark_ddos" ]]; then
    printf 'Error: DDoS benchmark executable not found or not executable: %s\n' \
        "$benchmark_ddos" >&2
    exit 1
fi

if [[ ! -d "$data_dir" ]]; then
    printf 'Error: dataset directory not found: %s\n' "$data_dir" >&2
    exit 1
fi

if [[ ! -f "$ddos_archive" ]]; then
    printf 'Error: DDoS dataset archive not found: %s\n' \
        "$ddos_archive" >&2
    exit 1
fi

# mapfile -t datasets < <(find "$data_dir" -maxdepth 1 -type f -name '*.csv' -print | sort)

mapfile -t datasets < <(find "$data_dir" -maxdepth 1 -type f -name '*.dat' -print | sort)
 
if (( ${#datasets[@]} == 0 )); then
    # printf 'Error: no CSV datasets found in %s\n' "$data_dir" >&2
    printf 'Error: no raw .dat datasets found in %s\n' "$data_dir" >&2
    exit 1
fi

mkdir -p -- "$(dirname -- "$output")"

: > "$output"

for dataset in "${datasets[@]}"; do
    relative_dataset="${dataset#"$script_dir"/}"

    for ((run = 1; run <= RUNS; run++)); do
        printf '%s < %s (run %d/%d)\n' \
            "$benchmark" "$relative_dataset" "$run" "$RUNS" >> "$output"

        "$benchmark" < "$dataset" >> "$output"
        printf '\n' >> "$output"
    done
done

for ((run = 1; run <= RUNS; run++)); do
    printf '%s < ddos (run %d/%d)\n' \
        "$benchmark_ddos" "$run" "$RUNS" >> "$output"

    unzip -p "$ddos_archive" | "$benchmark_ddos" >> "$output"
    printf '\n' >> "$output"
done

printf 'Benchmark results written to %s\n' "$output"
