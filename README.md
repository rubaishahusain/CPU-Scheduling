# CPU Scheduling Simulator (C)

A menu-driven console project that demonstrates three CPU scheduling algorithms:
- First Come First Served (FCFS)
- Non-preemptive Shortest Job First (SJF)
- Round Robin (RR)

## Requirements
- GCC or another standard C compiler
- Terminal / Command Prompt

## Compile
```bash
gcc cpu_scheduling.c -o cpu_scheduling
```

## Run
Windows:
```bash
cpu_scheduling.exe
```
Linux / macOS:
```bash
./cpu_scheduling
```

## Input
Enter the number of processes, then each process's arrival time and burst time. Select an algorithm from the menu. For Round Robin, enter a positive time quantum.

## Output
The simulator displays each process's completion time, turnaround time, waiting time, and the average waiting and turnaround times.

## Formulas
- Completion Time (CT): time when a process finishes.
- Turnaround Time (TAT) = CT - Arrival Time.
- Waiting Time (WT) = TAT - Burst Time.

## Notes
This is an educational simulation. SJF is non-preemptive. The program models scheduling decisions; it does not change the host operating system's real CPU scheduler.
