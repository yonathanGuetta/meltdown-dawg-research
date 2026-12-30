import csv
import re
import sys
import statistics
from pathlib import Path
from collections import defaultdict

batch = Path(sys.argv[1])
groups = defaultdict(list)
rows = []

for path in sorted(batch.glob("*_run*/zsim.out")):
    app = path.parent.name.split("_run")[0]

    stats = path.read_text()
    stats = re.split(r"(?m)^root:\s*#", stats)[-1]

    log = (path.parent / "run.log").read_text()
    cfg = (path.parent / "out.cfg").read_text()

    phase = int(re.search(
        r"(?m)^ phase:\s*(\d+)", stats
    ).group(1))

    phase_length = int(re.search(
        r"phaseLength\s*=\s*(\d+)", cfg
    ).group(1))

    edges = int(re.search(
        r"Graph has \d+ nodes and (\d+)", log
    ).group(1))

    cycles = phase * phase_length
    cpe = cycles / edges

    groups[app].append(cpe)

    rows.append({
        "algorithm": app,
        "run": path.parent.name,
        "phases": phase,
        "phase_length": phase_length,
        "estimated_cycles": cycles,
        "edges": edges,
        "estimated_cycles_per_edge": cpe
    })

assert rows, "No results found"

output = batch / "cycles_per_edge.csv"

with output.open("w", newline="") as f:
    writer = csv.DictWriter(f, fieldnames=list(rows[0]))
    writer.writeheader()
    writer.writerows(rows)

for app, values in sorted(groups.items()):
    mean = statistics.mean(values)
    std = statistics.stdev(values) if len(values) > 1 else 0

    print(
        f"{app}: Runs={len(values)} "
        f"Mean={mean:.6f} STD={std:.6f}"
    )

print("Saved:", output)
