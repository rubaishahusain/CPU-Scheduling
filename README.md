# CPU Scheduling Simulator

A simple, menu-driven **CPU Scheduling Simulator** developed using the C programming language as an Operating Systems project.

This project demonstrates how an operating system manages CPU scheduling by implementing three commonly used scheduling algorithms.

## Features

- **FCFS (First Come First Served):** Executes processes according to their arrival time.
- **SJF (Shortest Job First):** Executes the available process with the shortest burst time (non-preemptive).
- **Round Robin (RR):** Allocates CPU time to each process using a user-defined time quantum.
- Process management using Process ID (PID).
- Input of Arrival Time and Burst Time.
- Calculation of Completion Time.
- Calculation of Waiting Time.
- Calculation of Turnaround Time.
- Average Waiting Time and Average Turnaround Time.

## Technologies Used

- **Language:** C
- **Compiler:** GCC
- **IDE:** Visual Studio Code
- **Concepts:** Structures, Arrays, Functions, Loops, CPU Scheduling and Process Management.

## Scheduling Algorithms

| Algorithm | Description |
|---|---|
| FCFS | Processes execute in order of arrival. |
| SJF | The process with the shortest burst time is selected from available processes. |
| Round Robin | Each process receives CPU time according to a fixed time quantum. |

## Formulas

**Completion Time (CT)**

The time at which a process finishes execution.

**Turnaround Time (TAT)**

TAT = Completion Time - Arrival Time

**Waiting Time (WT)**

WT = Turnaround Time - Burst Time

**Average Waiting Time**

Average WT = Total Waiting Time / Number of Processes

**Average Turnaround Time**

Average TAT = Total Turnaround Time / Number of Processes

## How to Run

### 1. Clone the Repository

```bash
git clone https://github.com/USERNAME/CPU-Scheduling-Simulator.git
```

### 2. Open the Project Folder

```bash
cd CPU-Scheduling-Simulator
```

### 3. Compile the Program

```bash
gcc cpu_scheduling.c -o cpu_scheduling
```

### 4. Run the Program

**Windows:**

```bash
cpu_scheduling.exe
```

**Linux/macOS:**

```bash
./cpu_scheduling
```

## How to Use

1. Run the program.
2. Enter the number of processes.
3. Enter the Arrival Time and Burst Time for each process.
4. Select a scheduling algorithm from the menu.
5. For Round Robin, enter the desired time quantum.
6. View the scheduling results and calculated statistics.
7. Select another algorithm or exit.

## Project Structure

```text
CPU-Scheduling-Simulator/
│
├── cpu_scheduling.c
├── README.md
└── .gitignore
```

## Learning Objectives

- Understand CPU scheduling in Operating Systems.
- Learn how different scheduling algorithms work.
- Practice implementing algorithms using C.
- Understand process execution and scheduling performance.
- Improve programming skills using structures, arrays and functions.

## Limitations

- Supports a maximum of 50 processes.
- SJF is implemented as a non-preemptive algorithm.
- The program is a simulation and does not control the actual operating system's CPU scheduler.
- Results are displayed in the console.
