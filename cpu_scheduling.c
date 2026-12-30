#include <stdio.h>
#include <stdlib.h>

#define MAX 50

typedef struct {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int waiting;
    int turnaround;
    int completion;
} Process;

void readProcesses(Process p[], int *n) {
    int i;
    printf("Number of processes (1-%d): ", MAX);
    scanf("%d", n);

    if (*n < 1 || *n > MAX) {
        printf("Invalid number of processes.\n");
        *n = 0;
        return;
    }

    for (i = 0; i < *n; i++) {
        p[i].pid = i + 1;
        printf("\nProcess P%d\n", p[i].pid);
        printf("Arrival time: ");
        scanf("%d", &p[i].arrival);
        printf("Burst time: ");
        scanf("%d", &p[i].burst);

        if (p[i].arrival < 0 || p[i].burst <= 0) {
            printf("Arrival time must be >= 0 and burst time must be > 0.\n");
            *n = 0;
            return;
        }

        p[i].remaining = p[i].burst;
        p[i].waiting = 0;
        p[i].turnaround = 0;
        p[i].completion = 0;
    }
}

void printResults(Process p[], int n, const char *title) {
    int i;
    double totalWT = 0, totalTAT = 0;

    printf("\n--- %s ---\n", title);
    printf("PID\tAT\tBT\tCT\tTAT\tWT\n");

    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].arrival, p[i].burst,
               p[i].completion, p[i].turnaround, p[i].waiting);
        totalWT += p[i].waiting;
        totalTAT += p[i].turnaround;
    }

    printf("\nAverage waiting time: %.2f\n", totalWT / n);
    printf("Average turnaround time: %.2f\n", totalTAT / n);
}

void fcfs(Process input[], int n) {
    Process p[MAX], temp;
    int i, j, time = 0;

    for (i = 0; i < n; i++) p[i] = input[i];

    /* Sort by arrival time; preserve PID order when arrival times match. */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (p[j].arrival > p[j + 1].arrival) {
                temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }

    for (i = 0; i < n; i++) {
        if (time < p[i].arrival) time = p[i].arrival;
        time += p[i].burst;
        p[i].completion = time;
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
    }

    printResults(p, n, "First Come First Served (FCFS)");
}

void sjf(Process input[], int n) {
    Process p[MAX];
    int done[MAX] = {0};
    int completed = 0, time = 0, i, selected;

    for (i = 0; i < n; i++) p[i] = input[i];

    while (completed < n) {
        selected = -1;

        for (i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival <= time) {
                if (selected == -1 || p[i].burst < p[selected].burst ||
                    (p[i].burst == p[selected].burst &&
                     p[i].arrival < p[selected].arrival)) {
                    selected = i;
                }
            }
        }

        if (selected == -1) {
            time++;
            continue;
        }

        time += p[selected].burst;
        p[selected].completion = time;
        p[selected].turnaround = time - p[selected].arrival;
        p[selected].waiting = p[selected].turnaround - p[selected].burst;
        done[selected] = 1;
        completed++;
    }

    printResults(p, n, "Shortest Job First (Non-preemptive SJF)");
}

void roundRobin(Process input[], int n) {
    Process p[MAX];
    int queue[MAX], front = 0, rear = 0, qcount = 0;
    int inQueue[MAX] = {0};
    int completed = 0, time = 0, i, idx, slice, quantum;

    for (i = 0; i < n; i++) {
        p[i] = input[i];
        p[i].remaining = p[i].burst;
    }

    printf("Enter time quantum: ");
    scanf("%d", &quantum);
    if (quantum <= 0) {
        printf("Time quantum must be greater than zero.\n");
        return;
    }

    /* Start at the earliest arrival time. */
    time = p[0].arrival;
    for (i = 1; i < n; i++)
        if (p[i].arrival < time) time = p[i].arrival;

    while (completed < n) {
        /* Add all newly arrived processes in input/PID order. */
        for (i = 0; i < n; i++) {
            if (!inQueue[i] && p[i].remaining > 0 && p[i].arrival <= time) {
                queue[rear] = i;
                rear = (rear + 1) % MAX;
                qcount++;
                inQueue[i] = 1;
            }
        }

        if (qcount == 0) {
            time++;
            continue;
        }

        idx = queue[front];
        front = (front + 1) % MAX;
        qcount--;
        slice = (p[idx].remaining < quantum) ? p[idx].remaining : quantum;
        p[idx].remaining -= slice;
        time += slice;

        /* Add processes that arrived during this time slice. */
        for (i = 0; i < n; i++) {
            if (!inQueue[i] && p[i].remaining > 0 && p[i].arrival <= time) {
                queue[rear] = i;
                rear = (rear + 1) % MAX;
                qcount++;
                inQueue[i] = 1;
            }
        }

        if (p[idx].remaining > 0) {
            queue[rear] = idx;
            rear = (rear + 1) % MAX;
            qcount++;
        } else {
            p[idx].completion = time;
            p[idx].turnaround = p[idx].completion - p[idx].arrival;
            p[idx].waiting = p[idx].turnaround - p[idx].burst;
            completed++;
        }
    }

    printResults(p, n, "Round Robin (RR)");
}

int main(void) {
    Process processes[MAX];
    int n = 0, choice;

    printf("=====================================\n");
    printf("     CPU SCHEDULING SIMULATOR\n");
    printf("=====================================\n");

    readProcesses(processes, &n);
    if (n == 0) return 1;

    do {
        printf("\nMenu\n");
        printf("1. FCFS Scheduling\n");
        printf("2. Non-preemptive SJF Scheduling\n");
        printf("3. Round Robin Scheduling\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                fcfs(processes, n);
                break;
            case 2:
                sjf(processes, n);
                break;
            case 3:
                roundRobin(processes, n);
                break;
            case 4:
                printf("Exiting CPU Scheduling Simulator.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}
