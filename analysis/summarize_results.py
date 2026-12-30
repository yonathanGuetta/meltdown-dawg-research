import csv
import sys
import re
import statistics
from pathlib import Path
from collections import defaultdict

batch = Path(sys.argv[1])
groups = defaultdict(list)

for path in sorted(batch.glob("*_run*/cache_metrics.csv")):
    app = path.parent.name.split("_run")[0]

    with path.open() as f:
        for row in csv.DictReader(f):
            cache = row["cache"]

            for metric in [
                "hits", "misses", "accesses",
                "hit_rate", "miss_rate", "mpki"
            ]:
                groups[(app, cache, metric)].append(
                    float(row[metric])
                )

    content = (path.parent / "zsim.out").read_text()
    content = re.split(r"(?m)^root:\s*#", content)[-1]

    cycles = sum(map(int, re.findall(
        r"(?m)^ {3}cycles:\s+(\d+)", content
    )))

    instrs = sum(map(int, re.findall(
        r"(?m)^ {3}instrs:\s+(\d+)", content
    )))

    assert cycles > 0 and instrs > 0

    groups[(app, "CPU", "cycles_sum")].append(cycles)
    groups[(app, "CPU", "instructions")].append(instrs)
    groups[(app, "CPU", "ipc")].append(instrs / cycles)

assert groups, "No experiment results found"

rows = []

for (app, cache, metric), values in sorted(groups.items()):
    mean = statistics.mean(values)
    std = statistics.stdev(values) if len(values) > 1 else 0

    rows.append({
        "algorithm": app,
        "cache": cache,
        "metric": metric,
        "runs": len(values),
        "mean": round(mean, 6),
        "std": round(std, 6),
        "min": min(values),
        "max": max(values),
        "cv_percent": round(
            100 * std / mean, 6
        ) if mean else 0
    })

output = batch / "summary.csv"

with output.open("w", newline="") as f:
    writer = csv.DictWriter(f, fieldnames=list(rows[0]))
    writer.writeheader()
    writer.writerows(rows)

for row in rows:
    if row["metric"] in ["ipc", "hit_rate", "mpki"]:
        print(
            f'{row["algorithm"]:4} '
            f'{row["cache"]:4} '
            f'{row["metric"]:10} '
            f'Mean={row["mean"]:12.6f} '
            f'STD={row["std"]:10.6f} '
            f'CV={row["cv_percent"]:.4f}%'
        )

print("\nSaved:", output)
