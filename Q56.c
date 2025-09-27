Q.2 Write the program to simulate Non-preemptive Priority scheduling. The arrival time and 
first CPU burst and priority for different n number of processes should be input to the algorithm. 
Assume the fixed IO waiting time (2 units). The next CPU-burst should be generated randomly. 
The output should give Gantt chart, turnaround time and waiting time for each process. Also find 
the average waiting time and turnaround time. 

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_BURSTS 3
#define IO_TIME 2

typedef struct {
    int pid;
    int arrival_time;
    int cpu_bursts[MAX_BURSTS];
    int current_burst;
    int remaining_bursts;
    int priority;
    int completion_time;
    int waiting_time;
    int turnaround_time;
    int io_completion_time; // time when IO finishes
    int is_completed;
} Process;

// Generate next CPU burst randomly between 1 and 5
int generate_next_burst() {
    return (rand() % 5) + 1;
}

// Select process with highest priority (lowest priority number) among arrived and not completed
int select_process(Process processes[], int n, int current_time) {
    int idx = -1;
    int highest_priority = 1e9;

    for (int i = 0; i < n; i++) {
        if (!processes[i].is_completed && processes[i].arrival_time <= current_time && processes[i].current_burst < MAX_BURSTS) {
            if (processes[i].priority < highest_priority) {
                highest_priority = processes[i].priority;
                idx = i;
            } else if (processes[i].priority == highest_priority) {
                // Tie-breaker: select process with earlier arrival time
                if (processes[i].arrival_time < processes[idx].arrival_time) {
                    idx = i;
                }
            }
        }
    }
    return idx;
}

int main() {
    int n;
    Process processes[MAX_PROCESSES];
    int gantt_chart[1000], gantt_index = 0;

    srand(time(NULL));

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input process data
    for (int i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        printf("Process %d arrival time: ", i + 1);
        scanf("%d", &processes[i].arrival_time);
        printf("Process %d first CPU burst: ", i + 1);
        scanf("%d", &processes[i].cpu_bursts[0]);
        printf("Process %d priority (lower number = higher priority): ", i + 1);
        scanf("%d", &processes[i].priority);

        for (int b = 1; b < MAX_BURSTS; b++) processes[i].cpu_bursts[b] = 0;
        processes[i].current_burst = 0;
        processes[i].remaining_bursts = MAX_BURSTS;
        processes[i].completion_time = 0;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].io_completion_time = -1;
        processes[i].is_completed = 0;
    }

    int time = 0;
    int completed = 0;

    printf("\nSimulating Non-preemptive Priority Scheduling with fixed I/O (2 units) and random CPU bursts...\n");

    while (completed < n) {
        // Update arrival times for processes finishing I/O
        for (int i = 0; i < n; i++) {
            if (processes[i].io_completion_time != -1 && processes[i].io_completion_time <= time) {
                processes[i].arrival_time = processes[i].io_completion_time;
                processes[i].io_completion_time = -1;
            }
        }

        int idx = select_process(processes, n, time);

        if (idx == -1) {
            // CPU idle
            gantt_chart[gantt_index++] = 0;  // 0 for idle
            time++;
        } else {
            Process *p = &processes[idx];

            // Execute current CPU burst
            int burst_time = p->cpu_bursts[p->current_burst];
            for (int t = 0; t < burst_time; t++) {
                gantt_chart[gantt_index++] = p->pid;
                time++;
            }

            p->current_burst++;
            p->remaining_bursts--;

            if (p->remaining_bursts > 0) {
                // Simulate I/O waiting time
                p->io_completion_time = time + IO_TIME;

                // Generate next CPU burst randomly
                p->cpu_bursts[p->current_burst] = generate_next_burst();

                // Update arrival time to I/O completion time
                p->arrival_time = p->io_completion_time;
            } else {
                // Process completed
                p->completion_time = time;
                p->is_completed = 1;
                completed++;
            }
        }
    }

    // Calculate turnaround and waiting times
    double total_tat = 0, total_wt = 0;

    printf("\nProcess\tArrival\tPriority\tCompletion\tTurnaround\tWaiting\n");
    for (int i = 0; i < n; i++) {
        Process p = processes[i];

        int total_cpu = 0;
        for (int b = 0; b < MAX_BURSTS; b++) total_cpu += p.cpu_bursts[b];

        p.turnaround_time = p.completion_time - processes[i].arrival_time + (MAX_BURSTS - 1) * IO_TIME;
        p.waiting_time = p.turnaround_time - total_cpu - (MAX_BURSTS - 1) * IO_TIME;

        printf("P%d\t%d\t%d\t\t%d\t\t%d\t\t%d\n",
               p.pid, processes[i].arrival_time, p.priority, p.completion_time,
               p.turnaround_time, p.waiting_time);

        total_tat += p.turnaround_time;
        total_wt += p.waiting_time;
    }

    printf("\nAverage Turnaround Time = %.2f\n", total_tat / n);
    printf("Average Waiting Time = %.2f\n", total_wt / n);

    // Print Gantt chart
    printf("\nGantt Chart (PID at each time unit, 0 = CPU idle):\n");
    for (int i = 0; i < gantt_index; i++) {
        printf("| %d ", gantt_chart[i]);
    }
    printf("|\n");

    return 0;
}
