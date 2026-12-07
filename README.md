# OS Hybrid Concurrency: Multi-Process & Multi-Thread Benchmark

A comparative Operating Systems implementation demonstrating **hybrid concurrency** (combining multi-processing and multi-threading) across low-level POSIX C (`fork` + `pthread`) and high-level Python (`multiprocessing` + `threading`). The project splits independent computational workloads across isolated child processes while parallelizing sub-tasks within each process using worker threads.

![Language](https://img.shields.io/badge/C-POSIX%20Threads-blue)
![Language](https://img.shields.io/badge/Python-3.8%2B-yellow)
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20macOS-lightgrey)

## Key Features

- **Hybrid Process-Thread Architecture:** Spawns two isolated child processes from the parent controller, with each child managing its own pool of three concurrent worker threads.
- **Lock-Free Shared Memory Partitioning:** Assigns disjoint array indices (`0`, `1`, `2`) to each worker thread within a process, eliminating race conditions without requiring mutex locks.
- **Parallel Range Summation (Process 1):** Partitions the summation of integers from `1` to `100,000` into three equal chunks (`1–33333`, `33334–66666`, `66667–100000`) and aggregates partial results after thread synchronization.
- **Concurrent Factorial Computation (Process 2):** Calculates factorials for `{5, 8, 10}` concurrently across three dedicated worker threads.
- **Cross-Language Execution Timing:** Measures end-to-end wall-clock execution time using `gettimeofday` in C and `time.time()` in Python to contrast native OS threads against Python's Global Interpreter Lock (GIL).

## Tech Stack

| Layer | Technology | Purpose |
| :--- | :--- | :--- |
| **Systems Implementation** | C (C11) / POSIX (`unistd.h`, `pthread.h`, `sys/wait.h`) | Native process forking, kernel-level multithreading, and process reaping |
| **High-Level Implementation** | Python 3.8+ (`multiprocessing`, `threading`) | Cross-platform process spawning and thread-based task execution |
| **Compiler & Build** | GCC / Clang (`-pthread`) | Compiling and linking POSIX thread libraries on Unix-like systems |
| **Timing & Profiling** | `sys/time.h` (`gettimeofday`) & `time` | Microsecond-resolution wall-clock runtime measurement |

## Directory Tree

```text
os-hybrid-concurrency/
├── op_p2_mahdi_hashemi.c      # C implementation using POSIX fork() and pthread_create()
├── op_p2_mahdihashemi.py      # Python implementation using multiprocessing and threading
├── .gitignore                 # Excludes compiled C binaries and Python cache artifacts
└── README.md                  # Project architecture, build instructions, and usage guide
```

## Setup & Run Commands

### Prerequisites

- **OS:** Linux or macOS (POSIX-compliant environment required for `fork()`, `sys/wait.h`, and `pthread.h`)
- **C Compiler:** `gcc` or `clang` with POSIX threads support
- **Python:** `python3 >= 3.8` (uses only Python Standard Library modules; no external `pip` packages required)

### Installation

```bash
git clone [https://github.com/KDmahdi/os-hybrid-concurrency.git](https://github.com/KDmahdi/os-hybrid-concurrency.git)
cd os-hybrid-concurrency
```

### Build & Execution

1. **Compile and run the C implementation:**

```bash
gcc -O2 -Wall -pthread op_p2_mahdi_hashemi.c -o op_p2_c
./op_p2_c
```

2. **Run the Python implementation:**

```bash
python3 op_p2_mahdihashemi.py
```

## Usage Snippets & Expected Output

### C Execution (`./op_p2_c`)

```bash
$ ./op_p2_c
Process 1 - Sum (1 to 100000): 5000050000
Process 2 - Factorials: 5!=120, 8!=40320, 10!=3628800
Total Execution Time: 0.000842 seconds
```

### Python Execution (`python3 op_p2_mahdihashemi.py`)

```bash
$ python3 op_p2_mahdihashemi.py
Process 1 - Sum (1 to 100000): 5000050000
Process 2 - Factorials: 5!=120, 8!=40320, 10!=3628800
Time: 0.01425
```

> **Note:** Because child processes execute concurrently, the print order between `Process 1` and `Process 2` is non-deterministic and depends on the OS kernel scheduler.

## Architecture & Configuration Notes

### Concurrency Hierarchy

| Execution Unit | C Primitive | Python Primitive | Workload Assigned |
| :--- | :--- | :--- | :--- |
| **Parent Process** | `main()` + `wait(NULL)` | `__main__` + `Process.join()` | Forks children and measures total wall-clock time |
| **Child Process 1** | `fork()` (`pid1 == 0`) | `multiprocessing.Process(target=process_one)` | Spawns 3 threads to compute $\sum_{i=1}^{100000} i$ |
| **Child Process 2** | `fork()` (`pid2 == 0`) | `multiprocessing.Process(target=process_two)` | Spawns 3 threads to compute $5!$, $8!$, and $10!$ |

### License

This project is open-source and available under the **MIT License**.
