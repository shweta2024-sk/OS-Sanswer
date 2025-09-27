Write the simulation program using SJF (non-preemptive). The arrival time and first CPU bursts of 
different jobs should be input to the system. The Assume the fixed I/O waiting time (2 units).The next 
CPU burst should be generated using random function. The output should give the Gantt chart, 
Turnaround Time and Waiting time for each process and average times.   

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
    int completion_time;
    int waiting_time;
    int turnaround_time;
    int start_time;
    int io_completion_time;
    int is_completed;
} Process;

// Generate next CPU burst randomly between 1 and 5
int generate_next_burst() {
    return (rand() % 5) + 1;
}

// Find next process to execute based on arrival and shortest next CPU burst (non-preemptive)
int select_process(Process processes[], int n, int current_time) {
    int idx = -1;
    int min_burst = 1e9;

    for (int i = 0; i < n; i++) {
        if (!processes[i].is_completed && processes[i].arrival_time <= current_time && processes[i].current_burst < MAX_BURSTS) {
            if (processes[i].cpu_bursts[processes[i].current_burst] < min_burst) {
                min_burst = processes[i].cpu_bursts[processes[i].current_burst];
                idx = i;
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

    // Input arrival time and first CPU burst
    for (int i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        printf("Process %d arrival time: ", i + 1);
        scanf("%d", &processes[i].arrival_time);
        printf("Process %d first CPU burst: ", i + 1);
        scanf("%d", &processes[i].cpu_bursts[0]);

        // Initialize other fields
        for (int b = 1; b < MAX_BURSTS; b++) processes[i].cpu_bursts[b] = 0;
        processes[i].current_burst = 0;
        processes[i].remaining_bursts = MAX_BURSTS;
        processes[i].completion_time = 0;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].start_time = -1;
        processes[i].io_completion_time = -1;
        processes[i].is_completed = 0;
    }

    int time = 0;
    int completed = 0;

    printf("\nSimulating non-preemptive SJF with fixed I/O (2 units) and random next CPU bursts...\n");

    while (completed < n) {
        // Update arrival times for processes coming back from I/O
        for (int i = 0; i < n; i++) {
            if (processes[i].io_completion_time != -1 && processes[i].io_completion_time <= time) {
                processes[i].arrival_time = processes[i].io_completion_time;
                processes[i].io_completion_time = -1;
            }
        }

        int idx = select_process(processes, n, time);

        if (idx == -1) {
            // CPU idle
            gantt_chart[gantt_index++] = 0; // 0 means CPU idle
            time++;
        } else {
            Process *p = &processes[idx];

            // If process is starting first time or after I/O
            if (p->start_time == -1 || p->arrival_time > time) {
                if (time < p->arrival_time) {
                    // CPU idle till process arrives
                    while (time < p->arrival_time) {
                        gantt_chart[gantt_index++] = 0;
                        time++;
                    }
                }
                p->start_time = time;
            }

            // Process CPU burst
            int burst_time = p->cpu_bursts[p->current_burst];
            for (int t = 0; t < burst_time; t++) {
                gantt_chart[gantt_index++] = p->pid;
                time++;
            }

            p->current_burst++;
            p->remaining_bursts--;

            if (p->remaining_bursts > 0) {
                // I/O wait - process unavailable for IO_TIME units
                p->io_completion_time = time + IO_TIME;
                // Update arrival time to IO completion
                p->arrival_time = p->io_completion_time;
            } else {
                // Process done
                p->completion_time = time;
                p->is_completed = 1;
                completed++;
            }
        }
    }

    // Calculate turnaround and waiting times
    double total_tat = 0, total_wt = 0;
    printf("\nProcess\tArrival\tCompletion\tTurnaround\tWaiting\n");
    for (int i = 0; i < n; i++) {
        Process p = processes[i];
        p.turnaround_time = p.completion_time - processes[i].arrival_time + (MAX_BURSTS - 1) * IO_TIME;
        int total_cpu = 0;
        for (int b = 0; b < MAX_BURSTS; b++) total_cpu += p.cpu_bursts[b];

        p.waiting_time = p.turnaround_time - total_cpu - (MAX_BURSTS - 1) * IO_TIME;

        printf("P%d\t%d\t%d\t\t%d\t\t%d\n", p.pid, processes[i].arrival_time, p.completion_time, p.turnaround_time, p.waiting_time);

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
