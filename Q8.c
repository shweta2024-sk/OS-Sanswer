Write the simulation program using FCFS. The arrival time and first CPU bursts of different jobs should be input to the system. Assume the fixed I/O waiting time (2 units). The next CPU burst should be generated using random function. The output should give the Gantt chart, Turnaround Time and Waiting time for each process and average times.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

typedef struct {
    int pid;
    int arrival_time;
    int cpu_burst;
    int next_cpu_burst;
    int io_time;      // fixed 2 units after first CPU burst
    int completion_time;
    int waiting_time;
    int turnaround_time;
    int executed_first_cpu;  // flag to check if first CPU burst done
} Process;

int main() {
    int n, i, current_time = 0, completed = 0;
    Process p[MAX];
    int gantt_chart[1000];
    int gantt_index = 0;

    srand(time(NULL));

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input arrival and first CPU burst
    for (i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter arrival time and first CPU burst for P%d: ", p[i].pid);
        scanf("%d %d", &p[i].arrival_time, &p[i].cpu_burst);
        p[i].next_cpu_burst = 0;
        p[i].io_time = 0;
        p[i].completion_time = 0;
        p[i].waiting_time = 0;
        p[i].turnaround_time = 0;
        p[i].executed_first_cpu = 0;
    }

    int is_completed[MAX] = {0};

    while (completed < n) {
        // Find next process in FCFS that has arrived and is not completed and not in I/O
        int idx = -1;
        int earliest_arrival = 1e9;

        for (i = 0; i < n; i++) {
            if (!is_completed[i] && p[i].arrival_time <= current_time && p[i].io_time == 0) {
                if (p[i].arrival_time < earliest_arrival) {
                    earliest_arrival = p[i].arrival_time;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            // CPU idle
            gantt_chart[gantt_index++] = 0;
            current_time++;
        } else {
            // Process runs its CPU burst
            int burst = p[idx].executed_first_cpu ? p[idx].next_cpu_burst : p[idx].cpu_burst;

            // Calculate waiting time: current_time - arrival_time if first run, else waiting after I/O
            if (!p[idx].executed_first_cpu) {
                p[idx].waiting_time += current_time - p[idx].arrival_time;
            } else {
                int wait_after_io = current_time - (p[idx].completion_time + 2);
                if (wait_after_io > 0)
                    p[idx].waiting_time += wait_after_io;
            }

            // Run process for burst time
            for (i = 0; i < burst; i++) {
                gantt_chart[gantt_index++] = p[idx].pid;
                current_time++;
            }

            p[idx].completion_time = current_time;

            if (!p[idx].executed_first_cpu) {
                // After first CPU burst, process does fixed 2 unit I/O
                p[idx].io_time = 2;
                // Generate next CPU burst randomly (1-6)
                p[idx].next_cpu_burst = rand() % 6 + 1;
                p[idx].executed_first_cpu = 1;
                // Process not completed yet
            } else {
                // Process finishes after second CPU burst
                is_completed[idx] = 1;
                completed++;
            }
        }

        // Decrement I/O timers
        for (i = 0; i < n; i++) {
            if (p[i].io_time > 0) {
                p[i].io_time--;
                if (p[i].io_time == 0) {
                    // I/O done, process arrival time updated to current_time for next CPU burst
                    p[i].arrival_time = current_time;
                }
            }
        }
    }

    // Calculate Turnaround Time = Completion - original arrival (first CPU)
    for (i = 0; i < n; i++) {
        p[i].turnaround_time = p[i].completion_time - (p[i].arrival_time - (p[i].executed_first_cpu ? 2 : 0));
    }

    // Print Gantt Chart
    printf("\nGantt Chart (PID per unit time, 0=Idle):\n");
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
