Q.2 Write the program to simulate Round Robin (RR) scheduling. The arrival time and first CPU- 
burst for different n number of processes should be input to the algorithm. Also give the time 
quantum as input. Assume the fixed IO waiting time (2 units). The next CPU-burst should be 
generated randomly. The output should give Gantt chart, turnaround time and waiting time for each 
process. Also find the average waiting time and turnaround time. 

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 20

typedef struct {
    int pid;
    int arrival_time;
    int burst;          // current CPU burst
    int remaining_burst;
    int waiting_time;
    int turnaround_time;
    int io_waiting;     // I/O waiting time counter
    int completed;
} Process;

int main() {
    int n, time_quantum;
    Process p[MAX_PROCESSES];
    int total_time = 0, completed = 0, current_time = 0;
    int queue[MAX_PROCESSES], front = 0, rear = 0;
    int visited[MAX_PROCESSES] = {0};

    srand(time(NULL));

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input processes arrival time and first CPU burst
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter arrival time for process P%d: ", i + 1);
        scanf("%d", &p[i].arrival_time);
        printf("Enter first CPU burst for process P%d: ", i + 1);
        scanf("%d", &p[i].burst);
        p[i].remaining_burst = p[i].burst;
        p[i].waiting_time = 0;
        p[i].turnaround_time = 0;
        p[i].io_waiting = 0;
        p[i].completed = 0;
    }

    printf("Enter time quantum: ");
    scanf("%d", &time_quantum);

    printf("\nGantt Chart:\n");

    // Enqueue function
    void enqueue(int x) {
        queue[rear++] = x;
    }

    // Dequeue function
    int dequeue() {
        if (front == rear) return -1;
        return queue[front++];
    }

    // Check if queue is empty
    int is_empty() {
        return front == rear;
    }

    // Add newly arrived processes at current_time to queue
    void add_arrived_processes(int current_time) {
        for (int i = 0; i < n; i++) {
            if (p[i].arrival_time <= current_time && !visited[i] && p[i].completed == 0) {
                enqueue(i);
                visited[i] = 1;
            }
        }
    }

    add_arrived_processes(0);

    while (completed < n) {
        if (is_empty()) {
            // If queue empty, increment time and check arrivals
            current_time++;
            add_arrived_processes(current_time);
            continue;
        }

        int idx = dequeue();

        // Process executes min(time quantum, remaining burst)
        int exec_time = (p[idx].remaining_burst > time_quantum) ? time_quantum : p[idx].remaining_burst;

        // Print which process runs and for how long
        printf("| P%d (%d) ", p[idx].pid, exec_time);

        current_time += exec_time;
        p[idx].remaining_burst -= exec_time;

        // During execution, check if new processes arrive and add them
        add_arrived_processes(current_time);

        if (p[idx].remaining_burst == 0) {
            // CPU burst finished, process goes to I/O wait (fixed 2 units) except last burst
            p[idx].io_waiting = 2;
        } else {
            // If burst not finished, put back to queue
            enqueue(idx);
        }

        // I/O waiting simulation: decrease io_waiting for all processes and when done,
        // generate next CPU burst randomly (1-5) and put process back to queue if not completed
        for (int i = 0; i < n; i++) {
            if (p[i].io_waiting > 0) {
                p[i].io_waiting--;
                if (p[i].io_waiting == 0 && p[i].remaining_burst == 0 && p[i].completed == 0) {
                    // Generate next CPU burst randomly (1-5)
                    int next_burst = rand() % 5 + 1;
                    p[i].burst = next_burst;
                    p[i].remaining_burst = next_burst;
                    // Add to queue
                    enqueue(i);
                }
            }
        }

        // Check if process completed fully (simulate only 1 CPU burst + I/O for simplicity)
        if (p[idx].remaining_burst == 0 && p[idx].io_waiting == 0) {
            p[idx].completed = 1;
            completed++;
            p[idx].turnaround_time = current_time - p[idx].arrival_time;
            p[idx].waiting_time = p[idx].turnaround_time - p[idx].burst;
        }
    }

    printf("|\n\n");

    int total_wt = 0, total_tat = 0;

    printf("Process\tArrival\tTurnaround\tWaiting\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t\t%d\n", p[i].pid, p[i].arrival_time, p[i].turnaround_time, p[i].waiting_time);
        total_wt += p[i].waiting_time;
        total_tat += p[i].turnaround_time;
    }

    printf("\nAverage Waiting Time: %.2f\n", (float)total_wt / n);
    printf("Average Turnaround Time: %.2f\n", (float)total_tat / n);

    return 0;
}
