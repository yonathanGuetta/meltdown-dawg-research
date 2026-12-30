#!/usr/bin/env bash

set -euo pipefail

ROOT=/workspace
ZSIM="$ROOT/external/zsim/build/opt/zsim"

export OMP_NUM_THREADS=8
export OMP_DYNAMIC=FALSE

REPEATS="${1:-3}"
BATCH=$(date +%Y%m%d_%H%M%S)

for app in bfs pr cc; do
    for run in $(seq 1 "$REPEATS"); do

        echo "=== $app | RUN $run/$REPEATS ==="

        OUT="$ROOT/results/repeated/$BATCH/${app}_run${run}"
        CFG="$ROOT/experiments/configs/baseline_roi_${app}_8threads.cfg"

        mkdir -p "$OUT"
        cd "$OUT"

        timeout -k 15s 600s "$ZSIM" "$CFG" \
            > run.log 2>&1

        grep -q 'ROI_BEGIN, exiting fast-forward' run.log
        grep -q 'ROI_END, entering fast-forward' run.log
        grep -Eq 'Verification:[[:space:]]+PASS' run.log

        if grep -Eq 'Verification:[[:space:]]+FAIL' run.log; then
            echo "VERIFICATION FAILED"
            exit 1
        fi

        test -s zsim.out

        python3 "$ROOT/analysis/extract_stats.py" \
            "$OUT/zsim.out"

        echo "RUN COMPLETED SUCCESSFULLY"

    done
done

echo "ALL EXPERIMENTS COMPLETED SUCCESSFULLY"
echo "Results: $ROOT/results/repeated/$BATCH"
