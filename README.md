# Meltdown and DAWG Research

## Research objective

Compare conventional cache behavior with
CAT and DAWG cache isolation mechanisms.

## Current milestone

- Reproducible Ubuntu development environment
- Docker development image
- External research dependencies
- GAP Benchmark Suite preliminary execution
- Configurable baseline cache simulator
- LRU replacement policy
- Automated correctness tests

## Build and run

    bash experiments/run_baseline.sh

## Docker execution

    docker run --rm \
      --user "$(id -u):$(id -g)" \
      -v "$PWD:/workspace" \
      meltdown-dawg-dev:1.0 \
      bash experiments/run_baseline.sh

## Metrics

- Cache accesses
- Cache hits
- Cache misses
- Cache evictions
- Cache hit rate

## Limitations

The current implementation is a functional
cache model, not a complete CPU simulator.

It does not reproduce transient execution,
Meltdown, CAT, or DAWG yet.

The demo uses synthetic memory addresses.
GAPBS has not yet been connected to the cache
simulator.

## Future work

- CAT cache partitioning
- DAWG protection-domain isolation
- Graph workload integration
- Comparative performance evaluation
