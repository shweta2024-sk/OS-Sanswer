2 Write the simulation program using FCFS. The arrival time and first CPU bursts of different 
jobs should be input to the system. Assume the fixed I/O waiting time (2 units). The next CPU 
burst should be generated using random function. The output should give the Gantt chart, 
Turnaround Time and Waiting time for each process and average times.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 20
#define MAX_BURSTS 5  // Number of CPU bursts per process

typedef struct {
    int pid;
    int arrival_time;
    int cpu_bursts[MAX_BURSTS];
    int num_bursts;
    int completion_time;
    int turnaround_time;
    int waiting_time;
} Process;

int main() {
    int n, i, j;
    int io_wait = 2;
    Process processes[MAX_PROCESSES];
    int current_time = 0;

    srand(time(NULL));

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input arrival time and first CPU burst
    for (i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        printf("Process %d:\n", processes[i].pid);
        printf(" Arrival time: ");
        scanf("%d", &processes[i].arrival_time);
        printf(" First CPU burst: ");
        scanf("%d", &processes[i].cpu_bursts[0]);
        // Randomly assign total number of bursts (1 to MAX_BURSTS)
        processes[i].num_bursts = 1 + rand() % MAX_BURSTS;

        // Generate random bursts for remaining bursts if any
        for (j = 1; j < processes[i].num_bursts; j++) {
            processes[i].cpu_bursts[j] = 1 + rand() % 10;
        }
    }

    // Sort processes by arrival time (simple bubble sort)
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (processes[j].arrival_time > processes[j + 1].arrival_time) {
                Process temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }

    printf("\nGantt Chart:\n");
    printf("Time\tProcess\n");

    // FCFS simulation with multiple CPU bursts per process and IO wait
    for (i = 0; i < n; i++) {
        if (current_time < processes[i].arrival_time)
            current_time = processes[i].arrival_time;

        for (j = 0; j < processes[i].num_bursts; j++) {
            // CPU burst
            printf("%d\tP%d\n", current_time, processes[i].pid);
            current_time += processes[i].cpu_bursts[j];

            // IO wait after CPU burst except after last burst
            if (j != processes[i].num_bursts - 1) {
                printf("%d\tI/O\n", current_time);
                current_time += io_wait;
            }
        }

        processes[i].completion_time = current_time;
        processes[i].turnaround_time = processes[i].completion_time - processes[i].arrival_time;

        // Waiting time = Turnaround - total CPU burst time - total IO wait time
        int total_cpu = 0;
        for (j = 0; j < processes[i].num_bursts; j++) {
            total_cpu += processes[i].cpu_bursts[j];
        }
        int total_io = io_wait * (processes[i].num_bursts - 1);
        processes[i].waiting_time = processes[i].turnaround_time - total_cpu - total_io;
    }

    // Display the results
    printf("\nProcess\tArrival\tCPU Bursts\tCompletion\tTurnaround\tWaiting\n");
    int total_tat = 0, total_wt = 0;
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t", processes[i].pid, processes[i].arrival_time);
        for (j = 0; j < processes[i].num_bursts; j++) {
            printf("%d ", processes[i].cpu_bursts[j]);
        }
        printf("\t\t%d\t\t%d\t\t%d\n", processes[i].completion_time, processes[i].turnaround_time, processes[i].waiting_time);

        total_tat += processes[i].turnaround_time;
        total_wt += processes[i].waiting_time;
    }

    printf("\nAverage Turnaround Time = %.2f\n", (float)total_tat / n);
    printf("Average Waiting Time = %.2f\n", (float)total_wt / n);

    return 0;
}
