import csv
import gzip
import json
import math
import zipfile
from collections import Counter

counts = Counter()

with zipfile.ZipFile("final_dataset.csv.zip") as archive:
    names = archive.namelist()
    if len(names) != 1:
        raise RuntimeError(f"Expected one CSV file, found: {names}")

    with archive.open(names[0]) as compressed_file:
        text_file = (line.decode("utf-8") for line in compressed_file)
        reader = csv.reader(text_file)

        header = next(reader)
        source_ip_column = 2

        for row in reader:
            counts[row[source_ip_column]] += 1

frequencies = list(counts.values())

stats = {
    "m": sum(frequencies),
    "distinct": len(frequencies),
    "l2": math.sqrt(sum(f * f for f in frequencies)),
    "top": max(frequencies),
}

print(json.dumps(stats, indent=2))