# Meltdown and DAWG Research

## Research objective

Study cache isolation mechanisms and compare
Baseline, CAT, and DAWG using graph workloads.

## Current milestone

A working preliminary baseline research environment.

- Ubuntu 20.04 Docker environment for ZSim
- Intel Pin instrumentation
- Eight simulated out-of-order CPU cores
- Three-level cache hierarchy
- GAP Benchmark Suite integration
- BFS, PageRank, and Connected Components
- Region of Interest (ROI) instrumentation
- Automated experiment execution
- Statistical analysis of simulation results

## Cache configuration

| Component | Configuration |
|---|---|
| CPU | 8 out-of-order cores |
| Frequency | 3 GHz |
| Cache line | 64 bytes |
| L1 instruction | 32 KB, 8 ways per core |
| L1 data | 32 KB, 8 ways per core |
| L2 | 256 KB, 8 ways per core |
| L3 | 16 MB, 16 ways, 8 banks |
| Private replacement | Experimental TreeLRU |
| L3 replacement | 2-bit NRU |
| Memory | DDR3-1333 |

## Preliminary experiments

Three graph algorithms were evaluated:

- BFS: Breadth-First Search
- PR: PageRank
- CC: Connected Components

Graph size: 65,536 vertices.
Graph edges: 909,646 undirected edges.

Nine experiments with eight OpenMP threads
completed successfully.

Three additional experiments with four OpenMP
threads completed successfully.

All twelve workload verification checks passed.

## Performance metrics

- Cache hits and misses
- Cache hit and miss rates
- MPKI
- Aggregate IPC
- Estimated cycles per edge
- Mean, standard deviation and coefficient of variation

## Project structure

- simulator/: Educational standalone cache model
- tests/: Standalone cache correctness tests
- external/: External research dependencies
- patches/: Changes to ZSim and GAPBS
- experiments/: Experiment scripts and configurations
- analysis/: Performance analysis scripts
- results/: Experimental results
- docs/: Dependencies and reproduction instructions

## Standalone cache demonstration

    bash experiments/run_baseline.sh

## ZSim experiments

From the configured ZSim Docker container:

    cd /workspace
    bash experiments/run_baseline_roi.sh 3

## Current limitations

This is a preliminary experimental baseline,
not a complete reproduction of the DAWG paper.

- CAT and DAWG are not implemented yet.
- Transient execution attacks are not reproduced.
- The experimental FilterCache modification affects timing.
- ROI boundaries are not exact cycle-level measurements.
- Cycles per edge is estimated from simulated phases.
- Cache miss metrics include coherence upgrade misses.
- Synchronization warnings require further investigation.
- Exact alignment with the paper requires further validation.
- Only three graph algorithms and one graph size were tested.

## Future work

1. Validate the baseline configuration.
2. Implement CAT cache partitioning.
3. Implement DAWG protection-domain isolation.
4. Validate isolation and replacement behavior.
5. Perform comparative performance experiments.
6. Analyze results against the original research.
