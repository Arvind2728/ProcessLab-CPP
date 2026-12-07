# ProcessLab · CPU Scheduling Studio

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus) ![Build](https://img.shields.io/badge/build-CMake-064F8C?logo=cmake) ![Offline](https://img.shields.io/badge/dashboard-offline-10B981)

**An interactive operating systems laboratory for exploring CPU scheduling policies, execution traces and process performance.**

![ProcessLab dashboard](docs/dashboard.png)

## Features

- Five scheduling policies: FCFS, non-preemptive SJF, preemptive SRTF, Round Robin and non-preemptive priority.
- Editable workloads (1–30 processes) and Round Robin quantum.
- Animated Gantt timeline, per-process metrics, average waiting-time comparison and CSV export.
- Native C++17 command-line engine with automated tests, plus a self-contained browser simulator.
- No paid APIs, external runtime packages or internet connection required.

## Quick start — dashboard

Extract the archive and open `dashboard.html` in a desktop browser. Edit arrivals, bursts and priorities, select a policy and click **Run simulation**. Use **Play trace** to inspect the execution order and **Export CSV** to save the current results. On GitHub, you can also rename `dashboard.html` to `index.html` and enable GitHub Pages from the main branch root for a public demo.

The browser runs a JavaScript port of the scheduling engine; it does **not** execute the native C++ binary. Both implementations are compared in the parity test below.

## Build and run the native C++ engine

Requirements: a C++17 compiler and CMake 3.16 or newer.

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Linux/macOS (single-config build):

```sh
./build/processlab RR 3 < docs/workload.txt
```

Windows (Visual Studio CMake generator, Command Prompt):

```bat
build\Release\processlab.exe RR 3 < docs\workload.txt
```

With a single-config Windows generator, use `build\processlab.exe` instead. The program accepts the policy as its first argument (`FCFS`, `SJF`, `SRTF`, `RR` or `Priority`) and quantum as its second argument. Input is the process count followed by one row per process: `ID arrival burst priority`. All times are integer units; IDs must be unique and cannot be `Idle`. Priority 0 is highest.

Example:

```text
3
P1 0 5 2
P2 1 2 1
P3 2 1 0
```

## Architecture

```mermaid
flowchart LR
  A[Workload input] --> B[Validation and stable arrival sort]
  B --> C[Ready queue and scheduling policy]
  C --> D[Execution slices]
  D --> E[Performance metrics]
  E --> F[CLI report or dashboard]
```

`src/scheduler.hpp` contains the reusable C++ engine. `src/main.cpp` reads the workload and prints its execution trace. `dashboard.html` contains the offline browser port and visual interface. The two engines share algorithm semantics, not a runtime connection.

## Algorithm overview

| Policy | Selection rule | Preemptive |
| --- | --- | --- |
| FCFS | Earliest ready queue entry | No |
| SJF | Smallest ready CPU burst | No |
| SRTF | Smallest remaining burst | Yes |
| RR | FIFO with fixed quantum | Yes |
| Priority | Lowest numeric priority | No |

Arrival ties preserve input order. Selection ties preserve ready-queue order; SRTF does not preempt for an equal remaining burst. RR enqueues newly arrived jobs before requeuing an expired job. Idle periods are recorded explicitly; adjacent slices of the same process are merged.

For `n` jobs and total CPU burst `B`, the simulation uses at most O(n log n + Bn) time and O(n + B) storage (including timeline). It advances one unit per busy tick and skips idle intervals.

## Metrics

- Turnaround = completion − arrival
- Waiting = turnaround − burst
- Response = first execution − arrival
- CPU utilization = total busy time / makespan × 100

The simulator assumes one CPU, no I/O bursts, no context-switch overhead and known burst durations. It is an educational model, not a real operating-system scheduler.

## Testing

The native suite covers hand-calculated cases, idle intervals, invalid input and randomized workload invariants (28,137 assertions). On a machine with Node.js, compare the browser and native execution traces and per-process metrics:

```sh
node tests/parity.js ./build/processlab
```

The parity test covers 150 seeded workload/policy combinations. GitHub Actions builds and runs the native suite automatically. Linux compilation was verified; Windows and macOS were not tested. Dashboard controls were tested in Chromium using injected HTML because file URL navigation is restricted in the test environment.

## Project structure

```text
ProcessLab/
├── dashboard.html
├── CMakeLists.txt
├── src/
│   ├── main.cpp
│   └── scheduler.hpp
├── tests/
│   ├── test.cpp
│   └── parity.js
├── docs/
│   ├── dashboard.png
│   ├── workload.txt
│   └── project-notes.md
├── .github/workflows/ci.yml
├── .gitignore
└── README.md
```

## Upload to GitHub

Create a public repository named `ProcessLab-CPP` without initializing a README. Extract this archive and upload the contents of the ProcessLab directory. Commit with `Initial commit: CPU scheduling simulator`. Review the code and customize the workload or add your own feature before presenting it as a portfolio project.
