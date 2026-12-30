# Reproduction Guide

## 1. Prerequisites

- x86-64 Linux or Windows with WSL2
- Docker
- Git
- Internet access for initial setup

Run the following commands from the Linux host.

## 2. Clone the research repository

    git clone https://github.com/yonathanGuetta/meltdown-dawg-research.git
    cd meltdown-dawg-research

## 3. Download external dependencies

    mkdir -p external

    git clone https://github.com/s5z/zsim.git external/zsim

    git -C external/zsim checkout f524c05647a152f44f85ad445de3dcf9e4610bfd

    git clone https://github.com/sbeamer/gapbs.git external/gapbs

    git -C external/gapbs checkout 941462c7c42e786e4e006a9211b0576ef78d23f7

## 4. Apply research patches

    git -C external/zsim apply ../../patches/zsim.patch

    git -C external/gapbs apply ../../patches/gapbs.patch

## 5. Install Intel Pin

Obtain Intel Pin version 2.14, build 71313,
GCC 4.4.7 Linux distribution.

Save the archive as:

    external/pin-2.14.tar.gz

Verify the archive against the checksum recorded
from the original research environment:

    sha256sum -c docs/pin.sha256

Extract the archive:

    tar -xzf external/pin-2.14.tar.gz -C external

Expected directory:

    external/pin-2.14-71313-gcc.4.4.7-linux

Intel Pin is not distributed with this repository.

## 6. Build the Docker image

    docker build -f Dockerfile.zsim -t meltdown-dawg-zsim:1.0 .

## 7. Start the research container

    docker run --rm -it \
      --cap-add=SYS_PTRACE \
      --security-opt seccomp=unconfined \
      --network=none \
      -v "$PWD:/workspace" \
      meltdown-dawg-zsim:1.0

The relaxed container security configuration is
required by the current legacy Pin setup.
Use only trusted code in this container.

## 8. Compile ZSim

Inside the container:

    git config --global --add safe.directory /workspace/external/zsim

    cd /workspace/external/zsim

    scons -j4

## 9. Compile GAPBS

    cd /workspace/external/gapbs

    make -j4 bfs pr cc

## 10. Run preliminary baseline experiments

    cd /workspace

    bash experiments/run_baseline_roi.sh 1

For three repetitions per algorithm:

    bash experiments/run_baseline_roi.sh 3

The script uses eight OpenMP threads.

## 11. Analyze results

Replace BATCH with the generated batch directory.

    python3 analysis/summarize_results.py results/repeated/BATCH

    python3 analysis/cycles_per_edge.py results/repeated/BATCH

## 12. Expected results

- Successful BFS, PageRank and CC execution
- ROI_BEGIN and ROI_END messages
- Verification: PASS
- ZSim statistics
- Cache metrics CSV files
- Statistical summary
- Estimated cycles per edge

Numerical results may vary between runs.

## 13. Limitations

See README.md for scientific and implementation
limitations.

This guide has not yet been validated through a
complete independent installation on a second PC.
