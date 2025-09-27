Write a C program to simulate Banker’s algorithm for the purpose of deadlock 
avoidance. Consider the following snapshot of system, A, B, C and D are the resource type. 
 
 
a) Calculate and display the content of need matrix? 
b) Is the system in safe state? If display the safe sequence. 
c) If a request from process P arrives for (0, 4, 2, 0) can it be granted immediately by keeping 
the system in safe state. Print a message.


#include <stdio.h>
#include <stdbool.h>

#define P 5 // Number of processes (example)
#define R 4 // Number of resource types (A,B,C,D)

void calculateNeed(int need[P][R], int max[P][R], int allocation[P][R]) {
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++)
            need[i][j] = max[i][j] - allocation[i][j];
}

bool isSafeState(int processes[], int avail[], int max[][R], int allot[][R]) {
    int need[P][R];
    calculateNeed(need, max, allot);
    
    bool finish[P] = {false};
    int safeSeq[P];
    int work[R];
    
    for (int i = 0; i < R; i++)
        work[i] = avail[i];
    
    int count = 0;
    while (count < P) {
        bool found = false;
        for (int p = 0; p < P; p++) {
            if (!finish[p]) {
                int j;
                for (j = 0; j < R; j++)
                    if (need[p][j] > work[j])
                        break;
                if (j == R) {
                    for (int k = 0; k < R; k++)
                        work[k] += allot[p][k];
                    safeSeq[count++] = p;
                    finish[p] = true;
                    found = true;
                }
            }
        }
        if (!found) {
            printf("System is NOT in safe state.\n");
            return false;
        }
    }
    
    printf("System is in safe state.\nSafe sequence is: ");
    for (int i = 0; i < P; i++)
        printf("P%d ", safeSeq[i]);
    printf("\n");
    return true;
}

int main() {
    // Sample data - you can replace with your snapshot data
    int processes[] = {0, 1, 2, 3, 4};
    
    int avail[] = {3, 3, 2, 2}; // Available resources
    
    int max[P][R] = {
        {7, 5, 3, 4},
        {3, 2, 2, 2},
        {9, 0, 2, 2},
        {2, 2, 2, 2},
        {4, 3, 3, 3}
    };
    
    int allot[P][R] = {
        {0, 1, 0, 0},
        {2, 0, 0, 1},
        {3, 0, 2, 1},
        {2, 1, 1, 0},
        {0, 0, 2, 1}
    };
    
    int need[P][R];
    calculateNeed(need, max, allot);
    
    printf("Need matrix:\n");
    for (int i = 0; i < P; i++) {
        for (int j = 0; j < R; j++)
            printf("%d ", need[i][j]);
        printf("\n");
    }
    
    isSafeState(processes, avail, max, allot);
    
    // Request example from process P1 = (0,4,2,0)
    int request[R] = {0, 4, 2, 0};
    int process_num = 1; // P1
    
    printf("Request from P%d: ", process_num);
    for(int i=0; i<R; i++) printf("%d ", request[i]);
    printf("\n");
    
    // Check if request can be granted
    bool canGrant = true;
    for(int i=0; i<R; i++){
        if(request[i] > need[process_num][i]){
            canGrant = false; // Request more than need
            break;
        }
        if(request[i] > avail[i]){
            canGrant = false; // Request more than available
            break;
        }
    }
    
    if(canGrant){
        // Pretend to allocate
        for(int i=0; i<R; i++){
            avail[i] -= request[i];
            allot[process_num][i] += request[i];
            need[process_num][i] -= request[i];
        }
        // Check safe state after allocation
        if(isSafeState(processes, avail, max, allot)){
            printf("Request can be granted immediately.\n");
        } else {
            printf("Request cannot be granted as it leads to unsafe state.\n");
        }
        // Rollback changes
        for(int i=0; i<R; i++){
            avail[i] += request[i];
            allot[process_num][i] -= request[i];
            need[process_num][i] += request[i];
        }
    } else {
        printf("Request cannot be granted immediately (exceeds need or available).\n");
    }
    
    return 0;
}
