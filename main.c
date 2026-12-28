#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 50

typedef struct {
    int pid, arrival, burst, priority;
    int completion, turnaround, waiting, response;
    int remaining, started;
} Process;

static void copy_processes(Process dst[], const Process src[], int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
        dst[i].completion = dst[i].turnaround = dst[i].waiting = 0;
        dst[i].response = -1;
        dst[i].remaining = src[i].burst;
        dst[i].started = 0;
    }
}

static void print_results(Process p[], int n, const char *algorithm) {
    double total_wait = 0.0, total_turn = 0.0;
    printf("\\n--- %s Results ---\\n", algorithm);
    printf("PID\\tAT\\tBT\\tPriority\\tCT\\tTAT\\tWT\\n");
    for (int i = 0; i < n; i++) {
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
        total_wait += p[i].waiting;
        total_turn += p[i].turnaround;
        printf("P%d\\t%d\\t%d\\t%d\\t\\t%d\\t%d\\t%d\\n",
               p[i].pid, p[i].arrival, p[i].burst, p[i].priority,
               p[i].completion, p[i].turnaround, p[i].waiting);
    }
    printf("Average waiting time   : %.2f\\n", total_wait / n);
    printf("Average turnaround time: %.2f\\n", total_turn / n);
}

static void sort_by_arrival(Process p[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (p[j].arrival < p[i].arrival ||
                (p[j].arrival == p[i].arrival && p[j].pid < p[i].pid)) {
                Process t = p[i]; p[i] = p[j]; p[j] = t;
            }
}

static void run_non_preemptive(const Process input[], int n, int mode) {
    Process p[MAX_PROCESSES];
    int done[MAX_PROCESSES] = {0};
    copy_processes(p, input, n);
    int time = 0, completed = 0;

    while (completed < n) {
        int chosen = -1;
        for (int i = 0; i < n; i++) {
            if (done[i] || p[i].arrival > time) continue;
            if (chosen == -1) chosen = i;
            else if (mode == 0 && (p[i].arrival < p[chosen].arrival ||
                     (p[i].arrival == p[chosen].arrival && p[i].pid < p[chosen].pid)))
                chosen = i;
            else if (mode == 1 && (p[i].burst < p[chosen].burst ||
                     (p[i].burst == p[chosen].burst && p[i].arrival < p[chosen].arrival)))
                chosen = i;
            else if (mode == 2 && (p[i].priority < p[chosen].priority ||
                     (p[i].priority == p[chosen].priority && p[i].arrival < p[chosen].arrival)))
                chosen = i;
        }
        if (chosen == -1) { time++; continue; }
        time += p[chosen].burst;
        p[chosen].completion = time;
        done[chosen] = 1;
        completed++;
    }

    print_results(p, n, mode == 0 ? "FCFS" : mode == 1 ? "SJF (Non-preemptive)" : "Priority (Non-preemptive)");
}

static void run_round_robin(const Process input[], int n, int quantum) {
    Process p[MAX_PROCESSES];
    int queue[MAX_PROCESSES], front = 0, rear = 0, count = 0;
    int enqueued[MAX_PROCESSES] = {0};
    copy_processes(p, input, n);
    sort_by_arrival(p, n);
    int time = 0, completed = 0;

    while (completed < n) {
        for (int i = 0; i < n; i++) {
            if (!enqueued[i] && p[i].arrival <= time) {
                queue[rear] = i;
                rear = (rear + 1) % MAX_PROCESSES;
                count++;
                enqueued[i] = 1;
            }
        }

        if (count == 0) { time++; continue; }

        int idx = queue[front];
        front = (front + 1) % MAX_PROCESSES;
        count--;

        int slice = p[idx].remaining < quantum ? p[idx].remaining : quantum;
        p[idx].remaining -= slice;
        time += slice;

        for (int i = 0; i < n; i++) {
            if (!enqueued[i] && p[i].arrival <= time) {
                queue[rear] = i;
                rear = (rear + 1) % MAX_PROCESSES;
                count++;
                enqueued[i] = 1;
            }
        }

        if (p[idx].remaining > 0) {
            queue[rear] = idx;
            rear = (rear + 1) % MAX_PROCESSES;
            count++;
        } else {
            p[idx].completion = time;
            completed++;
        }
    }
    print_results(p, n, "Round Robin");
}

int main(void) {
    Process processes[MAX_PROCESSES];
    int n, choice, quantum;

    printf("====================================\\n");
    printf("       CPU SCHEDULING SIMULATOR      \\n");
    printf("====================================\\n");
    printf("Enter number of processes (1-%d): ", MAX_PROCESSES);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_PROCESSES) {
        fprintf(stderr, "Invalid process count.\\n"); return 1;
    }

    for (int i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        printf("\\nProcess P%d\\n", i + 1);
        printf("Arrival time: ");
        if (scanf("%d", &processes[i].arrival) != 1 || processes[i].arrival < 0) {
            fprintf(stderr, "Arrival time must be a non-negative integer.\\n"); return 1;
        }
        printf("Burst time: ");
        if (scanf("%d", &processes[i].burst) != 1 || processes[i].burst <= 0) {
            fprintf(stderr, "Burst time must be a positive integer.\\n"); return 1;
        }
        printf("Priority (smaller number = higher priority): ");
        if (scanf("%d", &processes[i].priority) != 1) {
            fprintf(stderr, "Invalid priority.\\n"); return 1;
        }
    }

    do {
        printf("\\nSelect scheduling algorithm:\\n");
        printf("1. First Come First Serve (FCFS)\\n");
        printf("2. Shortest Job First (SJF, non-preemptive)\\n");
        printf("3. Priority Scheduling (non-preemptive)\\n");
        printf("4. Round Robin\\n");
        printf("5. Run all algorithms\\n");
        printf("0. Exit\\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Invalid menu choice.\\n"); return 1;
        }

        switch (choice) {
            case 1: run_non_preemptive(processes, n, 0); break;
            case 2: run_non_preemptive(processes, n, 1); break;
            case 3: run_non_preemptive(processes, n, 2); break;
            case 4:
                printf("Enter time quantum: ");
                if (scanf("%d", &quantum) != 1 || quantum <= 0) {
                    fprintf(stderr, "Time quantum must be positive.\\n"); return 1;
                }
                run_round_robin(processes, n, quantum);
                break;
            case 5:
                run_non_preemptive(processes, n, 0);
                run_non_preemptive(processes, n, 1);
                run_non_preemptive(processes, n, 2);
                printf("Enter time quantum for Round Robin: ");
                if (scanf("%d", &quantum) != 1 || quantum <= 0) {
                    fprintf(stderr, "Time quantum must be positive.\\n"); return 1;
                }
                run_round_robin(processes, n, quantum);
                break;
            case 0: printf("Exiting simulator.\\n"); break;
            default: printf("Please select a valid option.\\n");
        }
    } while (choice != 0);

    return 0;
}
