Write the simulation program using SJF(non-preemptive). The arrival time and first CPU bursts of 
different jobs should be input to the system. The Assume the fixed I/O waiting time (2 units).The next 
CPU burst should be generated using random function. The output should give the Gantt chart, 
Turnaround Time and Waiting time for each process and average times. 

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int pid;
    int arrival_time;
    int burst1;
    int burst2;
    int start_time1;
    int finish_time1;
    int start_time2;
    int finish_time2;
    int waiting_time;
    int turnaround_time;
} Process;

void sortByArrival(Process proc[], int n) {
    for(int i=0; i<n-1; i++) {
        for(int j=0; j<n-i-1; j++) {
            if(proc[j].arrival_time > proc[j+1].arrival_time) {
                Process temp = proc[j];
                proc[j] = proc[j+1];
                proc[j+1] = temp;
            }
        }
    }
}

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    
    Process proc[n];
    srand(time(0));
    
    // Input arrival time and first CPU burst
    for(int i=0; i<n; i++) {
        proc[i].pid = i+1;
        printf("Process %d arrival time: ", proc[i].pid);
        scanf("%d", &proc[i].arrival_time);
        printf("Process %d first CPU burst: ", proc[i].pid);
        scanf("%d", &proc[i].burst1);
        // Generate random second burst between 1 to 10
        proc[i].burst2 = rand() % 10 + 1;
    }
    
    // Sort by arrival time to start
    sortByArrival(proc, n);
    
    int time = 0;
    int completed = 0;
    int mark[n];
    for(int i=0; i<n; i++) mark[i] = 0; // to track completed first bursts
    
    printf("\nStarting Non-preemptive SJF Scheduling for first CPU bursts...\n");
    
    // Schedule first CPU burst (non-preemptive SJF)
    while(completed < n) {
        int idx = -1;
        int min_burst = 100000; // large number
        for(int i=0; i<n; i++) {
            if(proc[i].arrival_time <= time && mark[i] == 0) {
                if(proc[i].burst1 < min_burst) {
                    min_burst = proc[i].burst1;
                    idx = i;
                }
            }
        }
        if(idx != -1) {
            proc[idx].start_time1 = time;
            time += proc[idx].burst1;
            proc[idx].finish_time1 = time;
            proc[idx].waiting_time = proc[idx].start_time1 - proc[idx].arrival_time;
            mark[idx] = 1;
            completed++;
            printf("P%d [%d - %d]  ", proc[idx].pid, proc[idx].start_time1, proc[idx].finish_time1);
        } else {
            time++; // CPU idle
        }
    }
    
    // I/O wait of 2 units after first burst, then second burst
    printf("\n\nStarting second CPU bursts after fixed 2 unit I/O wait...\n");
    
    completed = 0;
    int burst2_start[n];
    for(int i=0; i<n; i++) {
        // Second burst can start after finish_time1 + 2
        burst2_start[i] = proc[i].finish_time1 + 2;
    }
    
    // Reset mark for second burst
    for(int i=0; i<n; i++) mark[i] = 0;
    
    time = 0;
    while(completed < n) {
        int idx = -1;
        int min_burst = 100000;
        for(int i=0; i<n; i++) {
            if(burst2_start[i] <= time && mark[i] == 0) {
                if(proc[i].burst2 < min_burst) {
                    min_burst = proc[i].burst2;
                    idx = i;
                }
            }
        }
        if(idx != -1) {
            proc[idx].start_time2 = time;
            time += proc[idx].burst2;
            proc[idx].finish_time2 = time;
            proc[idx].waiting_time += proc[idx].start_time2 - burst2_start[idx];
            completed++;
            mark[idx] = 1;
            printf("P%d [%d - %d]  ", proc[idx].pid, proc[idx].start_time2, proc[idx].finish_time2);
        } else {
            time++; // CPU idle
        }
    }
    
    printf("\n\nCalculating Turnaround and Waiting times...\n");
    int total_turnaround = 0, total_waiting = 0;
    
    for(int i=0; i<n; i++) {
        proc[i].turnaround_time = proc[i].finish_time2 - proc[i].arrival_time;
        total_turnaround += proc[i].turnaround_time;
        total_waiting += proc[i].waiting_time;
        printf("Process %d: Turnaround Time = %d, Waiting Time = %d\n", proc[i].pid, proc[i].turnaround_time, proc[i].waiting_time);
    }
    
    printf("\nAverage Turnaround Time = %.2f\n", (float)total_turnaround/n);
    printf("Average Waiting Time = %.2f\n", (float)total_waiting/n);
    
    return 0;
}
