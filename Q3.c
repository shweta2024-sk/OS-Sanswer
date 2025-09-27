
//Write a C program to simulate Banker’s algorithm for the purpose of deadlock avoidance. 
Consider the following snapshot of system, A, B, C and D are the resource type. 
 
 
a) Calculate and display the content of need matrix? 
b) Is the system in safe state? If display the safe sequence. 
c) If a request from process P arrives for (0, 4, 2, 0) can it be granted immediately by keeping the 
system in safe state. Print a message
#include <stdio.h>
#include <stdbool.h>

#define P 5   // Number of processes
#define R 4   // Number of resource types

void calculateNeed(int need[P][R], int max[P][R], int allocation[P][R]) {
    for (int i = 0; i < P; i++) {
        for (int j = 0; j < R; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }
}

bool isSafe(int processes[], int avail[], int max[][R], int allot[][R]) {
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
                for (j = 0; j < R; j++) {
                    if (need[p][j] > work[j])
                        break;
                }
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

bool requestResources(int process_num, int request[], int avail[], int max[][R], int allot[][R]) {
    int need[P][R];
    calculateNeed(need, max, allot);

    // Check if request <= need
    for (int i = 0; i < R; i++) {
        if (request[i] > need[process_num][i]) {
            printf("Error: Process has exceeded its maximum claim.\n");
            return false;
        }
    }

    // Check if request <= available
    for (int i = 0; i < R; i++) {
        if (request[i] > avail[i]) {
            printf("Resources not available, process must wait.\n");
            return false;
        }
    }

    // Pretend to allocate requested resources
    for (int i = 0; i < R; i++) {
        avail[i] -= request[i];
        allot[process_num][i] += request[i];
        need[process_num][i] -= request[i];
    }

    // Check system safety after allocation
    if (isSafe(NULL, avail, max, allot)) {
        printf("Request can be granted immediately.\n");
        return true;
    } else {
        // Rollback
        for (int i = 0; i < R; i++) {
            avail[i] += request[i];
            allot[process_num][i] -= request[i];
            need[process_num][i] += request[i];
        }
        printf("Request cannot be granted as it leads to unsafe state.\n");
        return false;
    }
}

int main() {
    // Process IDs
    int processes[P] = {0, 1, 2, 3, 4};

    // Available Resources
    int avail[R] = {3, 3, 2, 2};

    // Max Resources for each process
    int max[P][R] = {
        {7, 5, 3, 4},
        {3, 2, 2, 2},
        {9, 0, 2, 2},
        {2, 2, 2, 2},
        {4, 3, 3, 3}
    };

    // Allocation Matrix
    int allot[P][R] = {
        {0, 1, 0, 3},
        {2, 0, 0, 0},
        {3, 0, 2, 1},
        {2, 1, 1, 0},
        {0, 0, 2, 1}
    };

    int need[P][R];
    calculateNeed(need, max, allot);

    printf("Need Matrix:\n");
    for (int i = 0; i < P; i++) {
        printf("P%d: ", i);
        for (int j = 0; j < R; j++) {
            printf("%d ", need[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    // Check system safe state and print safe sequence
    bool safe = isSafe(processes, avail, max, allot);
    printf("\n");

    // Request from P1 = {0, 4, 2, 0}
    int request[R] = {0, 4, 2, 0};
    printf("Request from P1: ");
    for (int i = 0; i < R; i++)
        printf("%d ", request[i]);
    printf("\n");

    requestResources(1, request, avail, max, allot);

    return 0;
}
