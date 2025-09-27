

Write a C program to simulate Banker’s algorithm for the purpose of deadlock avoidance. 
Consider the following snapshot of system, A, B, C and D are the resource type. 
 
 
a) Calculate and display the content of need matrix? 
b) Is the system in safe state? If display the safe sequence. 
c) If a request from process P arrives for (0, 4, 2, 0) can it be granted immediately by keeping the 
system in safe state. Print a message


#include <stdio.h>
#include <stdbool.h>

#define P 5  // Number of processes (example)
#define R 4  // Number of resource types (A, B, C, D)

// Function prototypes
void calculateNeed(int need[P][R], int max[P][R], int allot[P][R]);
bool isSafe(int processes, int avail[R], int max[P][R], int allot[P][R]);

int main() {
    // Example snapshot data
    int processes = P;
    int resources = R;

    // Allocation matrix
    int allot[P][R] = {
        {0, 0, 1, 2},
        {1, 0, 0, 0},
        {1, 3, 5, 4},
        {0, 6, 3, 2},
        {0, 0, 1, 4}
    };

    // Max matrix
    int max[P][R] = {
        {0, 0, 1, 2},
        {1, 7, 5, 0},
        {2, 3, 5, 6},
        {0, 6, 5, 2},
        {0, 6, 5, 6}
    };

    // Available resources
    int avail[R] = {1, 5, 2, 0};

    // Calculate Need matrix
    int need[P][R];
    calculateNeed(need, max, allot);

    printf("Need Matrix:\n");
    printf("P\\R  A B C D\n");
    for (int i = 0; i < processes; i++) {
        printf("P%d    ", i);
        for (int j = 0; j < resources; j++) {
            printf("%d ", need[i][j]);
        }
        printf("\n");
    }

    // Check safe state and print safe sequence
    bool safe = isSafe(processes, avail, max, allot);
    if (safe) {
        printf("\nThe system is in a safe state.\n");
    } else {
        printf("\nThe system is NOT in a safe state.\n");
    }

    // Request from a process, e.g., P1 (index 1)
    int proc = 1;
    int request[R] = {0, 4, 2, 0};
    printf("\nRequest from process P%d: ", proc);
    for (int i = 0; i < R; i++) printf("%d ", request[i]);
    printf("\n");

    // Check if request can be granted
    // Step 1: Check if request <= need
    bool can_grant = true;
    for (int i = 0; i < R; i++) {
        if (request[i] > need[proc][i]) {
            can_grant = false;
            break;
        }
    }

    if (!can_grant) {
        printf("Request exceeds process maximum needs. Cannot grant.\n");
        return 0;
    }

    // Step 2: Check if request <= available
    for (int i = 0; i < R; i++) {
        if (request[i] > avail[i]) {
            can_grant = false;
            break;
        }
    }

    if (!can_grant) {
        printf("Resources not available currently. Cannot grant.\n");
        return 0;
    }

    // Try to allocate resources temporarily
    for (int i = 0; i < R; i++) {
        avail[i] -= request[i];
        allot[proc][i] += request[i];
        need[proc][i] -= request[i];
    }

    // Check if safe after allocation
    if (isSafe(processes, avail, max, allot)) {
        printf("Request can be granted immediately. System remains in safe state.\n");
    } else {
        printf("Request cannot be granted as it leads to unsafe state.\n");
        // Rollback allocation
        for (int i = 0; i < R; i++) {
            avail[i] += request[i];
            allot[proc][i] -= request[i];
            need[proc][i] += request[i];
        }
    }

    return 0;
}

// Calculate Need matrix = Max - Allocation
void calculateNeed(int need[P][R], int max[P][R], int allot[P][R]) {
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++)
            need[i][j] = max[i][j] - allot[i][j];
}

// Safety algorithm to check system state
bool isSafe(int processes, int avail[R], int max[P][R], int allot[P][R]) {
    int need[P][R];
    calculateNeed(need, max, allot);

    int work[R];
    bool finish[P] = {false};

    for (int i = 0; i < R; i++)
        work[i] = avail[i];

    int count = 0;
    int safeSeq[P];

    while (count < processes) {
        bool found = false;
        for (int p = 0; p < processes; p++) {
            if (!finish[p]) {
                bool possible = true;
                for (int r = 0; r < R; r++) {
                    if (need[p][r] > work[r]) {
                        possible = false;
                        break;
                    }
                }
                if (possible) {
                    for (int r = 0; r < R; r++)
                        work[r] += allot[p][r];

                    safeSeq[count++] = p;
                    finish[p] = true;
                    found = true;
                }
            }
        }
        if (!found) {
            // No process could be allocated safely
            return false;
        }
    }

    // Print safe sequence
    printf("\nSafe sequence is: ");
    for (int i = 0; i < processes; i++) {
        printf("P%d", safeSeq[i]);
        if (i != processes - 1)
            printf(" -> ");
    }
    printf("\n");
    return true;
}
