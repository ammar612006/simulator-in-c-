# CPU Scheduling Simulator (C)

A console-based Operating Systems project that compares four CPU scheduling algorithms.

## Features
- FCFS (First Come First Serve)
- SJF (non-preemptive)
- Priority Scheduling (non-preemptive; smaller priority number means higher priority)
- Round Robin with user-defined time quantum
- Process arrival/burst/priority input
- Completion, turnaround, and waiting time calculations
- Average waiting and turnaround time

## Requirements
- GCC, Clang, or another C11-compatible compiler
- Windows, Linux, or macOS terminal

## Compile and run

### Windows (MinGW-w64)
```bash
gcc -std=c11 -Wall -Wextra -O2 main.c -o cpu_scheduler.exe
cpu_scheduler.exe
```

### Linux / macOS
```bash
gcc -std=c11 -Wall -Wextra -O2 main.c -o cpu_scheduler
./cpu_scheduler
```

## Definitions
- Completion Time (CT): time when a process finishes.
- Turnaround Time (TAT): CT - Arrival Time.
- Waiting Time (WT): TAT - Burst Time.

## Notes
SJF and Priority are implemented as non-preemptive algorithms. Priority uses a smaller integer as a higher priority. Round Robin is preemptive and uses a FIFO ready queue. This is a teaching simulator, not a real kernel scheduler.

## Example input
3 processes:
- P1: arrival 0, burst 5, priority 2
- P2: arrival 1, burst 3, priority 1
- P3: arrival 2, burst 1, priority 3

Choose option 5 to run all algorithms.
