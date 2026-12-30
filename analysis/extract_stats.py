import re
import csv
import sys
from pathlib import Path
from collections import defaultdict

def extract(path):
    content = path.read_text()
    dumps = re.split(r"(?m)^root:\s*#", content)
    content = dumps[-1]

    stats = defaultdict(lambda: defaultdict(int))
    level = None

    for line in content.splitlines():
        section = re.match(
            r"^ (mainCore|l1d|l1i|l2|l3):", line
        )

        if section:
            level = section.group(1)
            continue

        if re.match(r"^ \S", line):
            level = None

        metric = re.match(
            r"^ {3}(\w+):\s+(\d+)", line
        )

        if metric and level:
            key, value = metric.groups()
            stats[level][key] += int(value)

    rows = []

    for level in ["l1d", "l1i", "l2", "l3"]:
        s = stats[level]

        hits = sum(s[k] for k in [
            "hGETS", "hGETX", "fhGETS", "fhGETX"
        ])

        misses = sum(s[k] for k in [
            "mGETS", "mGETXIM", "mGETXSM"
        ])

        total = hits + misses

        rows.append({
            "cache": level,
            "hits": hits,
            "misses": misses,
            "accesses": total,
            "mpki": round(
                1000 * misses / stats["mainCore"]["instrs"], 6
            ) if stats["mainCore"]["instrs"] else 0,
            "hit_rate": round(
                100 * hits / total, 4
            ) if total else 0,
            "miss_rate": round(
                100 * misses / total, 4
            ) if total else 0
        })

    cycles = stats["mainCore"]["cycles"]
    instrs = stats["mainCore"]["instrs"]

    print("\n===", path.parent.name, "===")
    print("Core cycles sum:", cycles)
    print("Instructions:", instrs)
    print("Aggregate IPC:",
          round(instrs / cycles, 6) if cycles else 0)

    for row in rows:
        print(row)

    output = path.parent / "cache_metrics.csv"

    with output.open("w", newline="") as f:
        writer = csv.DictWriter(
            f, fieldnames=list(rows[0])
        )
        writer.writeheader()
        writer.writerows(rows)

    print("Saved:", output)

for filename in sys.argv[1:]:
    extract(Path(filename))
