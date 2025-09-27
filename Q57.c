Write a C program to simulate Banker’s algorithm for the purpose of deadlock 
avoidance. Consider the following snapshot of system, A, B, C and D are the resource type. 
  
 
a) Calculate and display the content of need matrix? 
b) Is the system in safe state? If display the safe sequence. 
c) If a request from process P arrives for (0, 4, 2, 0) can it be granted immediately by keeping the 
system in safe state. Print a message 

#include <stdio.h>
#include <stdbool.h>

#define P 5  // Number of processes (change as needed)
#define R 4  // Number of resource types (A,B,C,D)

void calculateNeed(int need[P][R], int max[P][R], int allot[P][R]) {
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++)
            need[i][j] = max[i][j] - allot[i][j];
}

bool isSafe(int processes[], int avail[], int max[][R], int allot[][R]) {
    int need[P][R];
    calculateNeed(need, max, allot);

    int work[R];
    bool finish[P] = {0};
    int safeSeq[P];
    int count = 0;

    for (int i = 0; i < R; i++)
        work[i] = avail[i];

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
            printf("System is NOT in safe state\n");
            return false;
        }
    }

    printf("System is in safe state.\nSafe sequence is: ");
    for (int i = 0; i < P; i++)
        printf("P%d ", safeSeq[i]);
    printf("\n");
    return true;
}

bool requestResource(int processNumber, int request[], int avail[], int max[][R], int allot[][R]) {
    int need[P][R];
    calculateNeed(need, max, allot);

    // Check if request <= need
    for (int i = 0; i < R; i++) {
        if (request[i] > need[processNumber][i]) {
            printf("Error: Process has exceeded its maximum claim.\n");
            return false;
        }
    }

    // Check if request <= available
    for (int i = 0; i < R; i++) {
        if (request[i] > avail[i]) {
            printf("Resources not available. Process must wait.\n");
            return false;
        }
    }

    // Pretend to allocate requested resources
    for (int i = 0; i < R; i++) {
        avail[i] -= request[i];
        allot[processNumber][i] += request[i];
        need[processNumber][i] -= request[i];
    }

    // Check if system is safe after allocation
    bool safe = isSafe((int[]){0,1,2,3,4}, avail, max, allot);

    // If not safe, rollback
    if (!safe) {
        for (int i = 0; i < R; i++) {
            avail[i] += request[i];
            allot[processNumber][i] -= request[i];
            need[processNumber][i] += request[i];
        }
        printf("Request cannot be granted immediately as it leads to unsafe state.\n");
    } else {
        printf("Request can be granted safely.\n");
    }

    return safe;
}

int main() {
    int processes[P] = {0, 1, 2, 3, 4};

    // Sample data: Replace with your system snapshot
    int avail[R] = {3, 3, 2, 1};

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
        {0, 0, 2, 2}
    };

    int need[P][R];
    calculateNeed(need, max, allot);

    // Display Need Matrix
    printf("Need Matrix:\n");
    for (int i = 0; i < P; i++) {
        printf("P%d: ", i);
        for (int j = 0; j < R; j++)
            printf("%d ", need[i][j]);
        printf("\n");
    }
    printf("\n");

    // Check system safe state
    if (isSafe(processes, avail, max, allot)) {
        // Example request from process P1 (index 1)
        int request[R] = {0, 4, 2, 0};
        printf("Request from P1: (0,4,2,0)\n");
        requestResource(1, request, avail, max, allot);
    }

    return 0;
}
