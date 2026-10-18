import argparse
import csv
import sys
from pathlib import Path

import numpy as np


def ip_from_key(key: int) -> str:
    key &= 0xFFFFFFFF
    return ".".join(
        str((key >> shift) & 255)
        for shift in (24, 16, 8, 0)
    )


def generate_keys(kind, total, unique, seed, batch_size):
    rng = np.random.default_rng(seed)
    zipf_exponent = 1.5  # Zipf exponent for generating skewed distributions

    generated = 0

    while generated < total:
        size = min(batch_size, total - generated)

        if kind == "uniform":
            keys = rng.integers(0, unique, size=size, dtype=np.uint32)

        elif kind == "zipf":
            # Zipf requires exponent > 1.
            keys = (rng.zipf(zipf_exponent, size=size) - 1) % unique
            keys = keys.astype(np.uint32)

        elif kind == "heavy50":
            heavy_count = size // 2
            keys = np.empty(size, dtype=np.uint32)
            keys[:heavy_count] = 0
            keys[heavy_count:] = rng.integers(
                1, unique, size=size - heavy_count, dtype=np.uint32
            )
            rng.shuffle(keys)

        elif kind == "heavy90":
            heavy_count = int(size * 0.9)
            keys = np.empty(size, dtype=np.uint32)
            keys[:heavy_count] = 0
            keys[heavy_count:] = rng.integers(
                1, unique, size=size - heavy_count, dtype=np.uint32
            )
            rng.shuffle(keys)

        elif kind == "bimodal":
            popular_count = int(size * 0.9)
            keys = np.empty(size, dtype=np.uint32)
            keys[:popular_count] = rng.integers(
                0, max(1, unique // 10),
                size=popular_count,
                dtype=np.uint32,
            )
            keys[popular_count:] = rng.integers(
                unique // 10, unique,
                size=size - popular_count,
                dtype=np.uint32,
            )
            rng.shuffle(keys)

        elif kind == "sequential":
            keys = (
                np.arange(generated, generated + size, dtype=np.uint64)
                % unique
            ).astype(np.uint32)

        else:
            raise ValueError(f"Unknown dataset type: {kind}")

        yield keys
        generated += size


def write_dataset(output, kind, total, unique, seed, batch_size):
    if output == "-":
        file = sys.stdout
        close_file = False
    else:
        file = Path(output).open("w", newline="")
        close_file = True

    try:
        writer = csv.writer(file)
        writer.writerow(["row", "flow_id", "source_ip"])

        row = 0

        for keys in generate_keys(
            kind=kind,
            total=total,
            unique=unique,
            seed=seed,
            batch_size=batch_size,
        ):
            for key in keys:
                writer.writerow([
                    row,
                    f"flow-{row}",
                    ip_from_key(int(key)),
                ])
                row += 1
    finally:
        if close_file:
            file.close()


def main():
    parser = argparse.ArgumentParser()

    parser.add_argument(
        "--type",
        choices=[
            "uniform",
            "zipf",
            "heavy50",
            "heavy90",
            "bimodal",
            "sequential",
        ],
        required=True,
    )

    parser.add_argument("--output", required=True)
    parser.add_argument("--total", type=int, default=10_000_000)
    parser.add_argument("--unique", type=int, default=1_000_000)
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--batch-size", type=int, default=100_000)

    args = parser.parse_args()

    write_dataset(
        output=args.output,
        kind=args.type,
        total=args.total,
        unique=args.unique,
        seed=args.seed,
        batch_size=args.batch_size,
    )


if __name__ == "__main__":
    main()