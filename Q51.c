Write the simulation program using FCFS. The arrival time and first CPU bursts of different 
jobs should be input to the system. Assume the fixed I/O waiting time (2 units). The next 
CPU burst should be generated using random function. The output should give the Gantt 
chart, Turnaround Time and Waiting time for each process and average 
times. 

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
} Process;

void generate_next_burst(Process *p) {
    // Generate random CPU burst between 1 and 5
    p->cpu_bursts[p->current_burst] = rand() % 5 + 1;
}

int main() {
    int n;
    Process processes[MAX_PROCESSES];
    int time = 0, completed = 0;
    int gantt_chart[1000], gantt_index = 0;

    srand(time(NULL));

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input arrival times and first CPU burst
    for (int i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        printf("Process %d arrival time: ", i + 1);
        scanf("%d", &processes[i].arrival_time);
        printf("Process %d first CPU burst: ", i + 1);
        scanf("%d", &processes[i].cpu_bursts[0]);

        processes[i].current_burst = 0;
        processes[i].remaining_bursts = MAX_BURSTS;
        processes[i].completion_time = 0;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].start_time = -1;
    }

    int index = 0; // index of process being executed
    int cpu_idle = 0;
    int time_remaining = 0; // remaining time for current CPU burst
    int io_wait_time = 0;
    int state = 0; // 0: CPU burst, 1: IO wait, 2: process done

    printf("\nSimulating FCFS with fixed I/O (2 units) and random next CPU bursts...\n");

    while (completed < n) {
        // Check if process can start (arrival time)
        if (index < n && processes[index].arrival_time <= time) {
            if (state == 0) {
                // Start CPU burst if not started
                if (time_remaining == 0) {
                    time_remaining = processes[index].cpu_bursts[processes[index].current_burst];
                    if (processes[index].start_time == -1) {
                        processes[index].start_time = time;
                    }
                }

                gantt_chart[gantt_index++] = processes[index].pid;
                time_remaining--;
                time++;

                if (time_remaining == 0) {
                    processes[index].current_burst++;
                    processes[index].remaining_bursts--;

                    if (processes[index].remaining_bursts > 0) {
                        // IO wait
                        state = 1;
                        io_wait_time = IO_TIME;
                    } else {
                        // Process done
                        state = 2;
                        processes[index].completion_time = time;
                        completed++;
                    }
                }
            } else if (state == 1) {
                // IO wait
                gantt_chart[gantt_index++] = 0; // 0 for CPU idle / IO
                time++;
                io_wait_time--;
                if (io_wait_time == 0) {
                    // Generate next CPU burst randomly
                    generate_next_burst(&processes[index]);
                    state = 0;
                }
            } else if (state == 2) {
                // Move to next process
                index++;
                state = 0;
                time_remaining = 0;
            }
        } else {
            // CPU idle (no process arrived yet)
            gantt_chart[gantt_index++] = 0;
            time++;
        }
    }

    // Calculate Turnaround time and Waiting time
    double total_tat = 0, total_wt = 0;
    printf("\nProcess\tArrival\tCompletion\tTurnaround\tWaiting\n");
    for (int i = 0; i < n; i++) {
        processes[i].turnaround_time = processes[i].completion_time - processes[i].arrival_time;
        processes[i].waiting_time = processes[i].turnaround_time;

        // Subtract CPU burst time and IO time from waiting time to get accurate waiting time
        int total_cpu = 0;
        for (int b = 0; b < MAX_BURSTS; b++) {
            total_cpu += processes[i].cpu_bursts[b];
        }
        int total_io = (MAX_BURSTS - 1) * IO_TIME;

        processes[i].waiting_time = processes[i].turnaround_time - total_cpu - total_io;

        total_tat += processes[i].turnaround_time;
        total_wt += processes[i].waiting_time;

        printf("P%d\t%d\t%d\t\t%d\t\t%d\n",
            processes[i].pid,
            processes[i].arrival_time,
            processes[i].completion_time,
            processes[i].turnaround_time,
            processes[i].waiting_time);
    }

    printf("\nAverage Turnaround Time = %.2f\n", total_tat / n);
    printf("Average Waiting Time = %.2f\n", total_wt / n);

    // Print Gantt Chart
    printf("\nGantt Chart (PID at each time unit, 0 = CPU idle or I/O):\n");
    for (int i = 0; i < gantt_index; i++) {
        printf("| %d ", gantt_chart[i]);
    }
    printf("|\n");

    return 0;
}
