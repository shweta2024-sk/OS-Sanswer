//Write the simulation program using SJF (non-preemptive). The arrival time and first CPU 
bursts of different jobs should be input to the system. Assume the fixed I/O waiting time (2 units). 
The next CPU burst should be generated using random function. The output should give the Gantt 
chart,   Turnaround   Time   and   Waiting   time   for   each    process    and    average    times. 


#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

typedef struct {
    int pid;
    int arrival_time;
    int cpu_burst;
    int remaining_cpu;  // to track the remaining burst for next CPU after I/O
    int completion_time;
    int waiting_time;
    int turnaround_time;
    int io_time;        // fixed 2 units
    int started;
} Process;

int main() {
    int n, i, j, time = 0, completed = 0;
    Process p[MAX];
    int gantt_chart[1000];  // store PID for each unit time (max length 1000)
    int gantt_index = 0;
    int fixed_io = 2;
    srand(time(NULL));

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter arrival time and first CPU burst for P%d: ", p[i].pid);
        scanf("%d %d", &p[i].arrival_time, &p[i].cpu_burst);
        p[i].remaining_cpu = 0;
        p[i].io_time = 0;
        p[i].started = 0;
    }

    int is_completed[MAX] = {0};
    int current_time = 0;
    int prev_process = -1;

    while (completed < n) {
        // Find process with minimum CPU burst that has arrived and not completed or waiting for I/O
        int idx = -1;
        int min_burst = 1e9;

        for (i = 0; i < n; i++) {
            // Process is ready if arrived, not completed, no I/O waiting, and has CPU burst remaining
            if (!is_completed[i] && p[i].arrival_time <= current_time && p[i].io_time == 0) {
                int burst = (p[i].remaining_cpu > 0) ? p[i].remaining_cpu : p[i].cpu_burst;
                if (burst < min_burst) {
                    min_burst = burst;
                    idx = i;
                }
                // If tie, choose earlier PID for consistency
                else if (burst == min_burst && idx != -1 && p[i].pid < p[idx].pid) {
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            // No process available to run, CPU is idle
            gantt_chart[gantt_index++] = 0; // 0 indicates idle
            current_time++;
        } else {
            // Run the selected process for the whole CPU burst (non-preemptive)
            int burst = (p[idx].remaining_cpu > 0) ? p[idx].remaining_cpu : p[idx].cpu_burst;

            // Record waiting time if first time running after arrival or I/O
            if (!p[idx].started) {
                p[idx].waiting_time += current_time - p[idx].arrival_time;
                p[idx].started = 1;
            } else {
                // after I/O, waiting is time - (completion + io)
                int wait_after_io = current_time - (p[idx].completion_time + fixed_io);
                if (wait_after_io > 0)
                    p[idx].waiting_time += wait_after_io;
            }

            // CPU burst execution (block)
            for (j = 0; j < burst; j++) {
                gantt_chart[gantt_index++] = p[idx].pid;
                current_time++;
            }

            // Update process info
            p[idx].completion_time = current_time;

            if (p[idx].remaining_cpu > 0) {
                p[idx].remaining_cpu = 0;
            } else {
                // Generate next CPU burst randomly for simulation (1 to 6)
                p[idx].remaining_cpu = rand() % 6 + 1;

                // Simulate fixed I/O waiting time
                p[idx].io_time = fixed_io;

                // After finishing this CPU burst, process goes to I/O for fixed time
            }

            // Mark process as completed if we want to finish after first CPU burst
            // but here, let's assume each process has only two CPU bursts (first + one after I/O)
            // So if io_time was just set, process not done
            if (p[idx].io_time == 0) {
                // Process finished all CPU bursts
                is_completed[idx] = 1;
                completed++;
            }
        }

        // Decrement I/O time for processes doing I/O
        for (i = 0; i < n; i++) {
            if (p[i].io_time > 0) {
                p[i].io_time--;
                if (p[i].io_time == 0) {
                    // I/O complete, ready for next CPU burst, arrival time updated to current_time
                    p[i].arrival_time = current_time;
                }
            }
        }
    }

    // Calculate Turnaround times
    for (i = 0; i < n; i++) {
        p[i].turnaround_time = p[i].completion_time - (p[i].arrival_time - fixed_io); // adjusted arrival for second CPU burst
    }

    // Print Gantt Chart
    printf("\nGantt Chart (PID for each time unit, 0=idle):\n");
    for (i = 0; i < gantt_index; i++) {
        if (gantt_chart[i] == 0)
            printf("| Idle ");
        else
            printf("| P%d ", gantt_chart[i]);
    }
    printf("|\n");

    printf("\nProcess\tTurnaround Time\tWaiting Time\n");
    int total_tat = 0, total_wt = 0;
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t\t%d\n", p[i].pid, p[i].turnaround_time, p[i].waiting_time);
        total_tat += p[i].turnaround_time;
        total_wt += p[i].waiting_time;
    }

    printf("\nAverage Turnaround Time = %.2f\n", (float)total_tat / n);
    printf("Average Waiting Time = %.2f\n", (float)total_wt / n);

    return 0;
}
