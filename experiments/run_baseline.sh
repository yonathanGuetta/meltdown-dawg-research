#!/usr/bin/env bash

set -euo pipefail

cd "$(dirname "$0")/.."

mkdir -p results

cmake -S . -B build
cmake --build build -j "$(nproc)"

./build/cache_tests | tee results/baseline_tests.txt

ctest --test-dir build --output-on-failure

./build/cache_simulator | tee results/baseline_demo.txt
