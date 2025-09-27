//Partially implement the Menu driven Banker's algorithm for accepting Allocation, Max from 
user. 
a) Accept Available 
b) Display Allocation, Max 
c) Find Need and display It, 
d) Display Available Consider the system with 3 resources types A,B, and C with 7,2,6 
instances respectively. 
Consider the following snapshot: 
 
 
Answer the following questions: 
a) Display the contents of Available array? 
b) Is there any deadlock? Print the message

#include <stdio.h>
#include <stdbool.h>

#define R 3  // Resources: A, B, C
#define MAX_PROCESSES 10

void calculateNeed(int need[MAX_PROCESSES][R], int max[MAX_PROCESSES][R], int allocation[MAX_PROCESSES][R], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < R; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }
}

void displayMatrix(int matrix[MAX_PROCESSES][R], int n, const char *name) {
    printf("\n%s Matrix:\n", name);
    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);
        for (int j = 0; j < R; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void displayArray(int arr[], int size, const char *name) {
    printf("\n%s: ", name);
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

bool isSafeState(int processes[], int avail[], int max[][R], int allot[][R], int n) {
    int need[MAX_PROCESSES][R];
    calculateNeed(need, max, allot, n);

    bool finish[MAX_PROCESSES] = {false};
    int safeSeq[MAX_PROCESSES];
    int work[R];

    for (int i = 0; i < R; i++)
        work[i] = avail[i];

    int count = 0;
    while (count < n) {
        bool found = false;
        for (int p = 0; p < n; p++) {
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
            printf("\nSystem is NOT in safe state. Deadlock might exist.\n");
            return false;
        }
    }

    printf("\nSystem is in safe state.\nSafe sequence is: ");
    for (int i = 0; i < n; i++)
        printf("P%d ", safeSeq[i]);
    printf("\n");
    return true;
}

int main() {
    int n;
    int total_resources[R] = {7, 2, 6};
    int allocation[MAX_PROCESSES][R];
    int max[MAX_PROCESSES][R];
    int available[R];
    int processes[MAX_PROCESSES];

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input Allocation matrix
    printf("\nEnter Allocation matrix:\n");
    for (int i = 0; i < n; i++) {
        processes[i] = i;
        printf("Process P%d: ", i);
        for (int j = 0; j < R; j++) {
            scanf("%d", &allocation[i][j]);
        }
    }

    // Input Max matrix
    printf("\nEnter Max matrix:\n");
    for (int i = 0; i < n; i++) {
        printf("Process P%d: ", i);
        for (int j = 0; j < R; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    // Calculate Available = total_resources - sum of allocations
    for (int j = 0; j < R; j++) {
        int sum_alloc = 0;
        for (int i = 0; i < n; i++) {
            sum_alloc += allocation[i][j];
        }
        available[j] = total_resources[j] - sum_alloc;
    }

    int choice;
    int need[MAX_PROCESSES][R];

    do {
        printf("\n--- MENU ---\n");
        printf("1. Display Allocation matrix\n");
        printf("2. Display Max matrix\n");
        printf("3. Calculate and Display Need matrix\n");
        printf("4. Display Available resources\n");
        printf("5. Check if system is in safe state\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayMatrix(allocation, n, "Allocation");
                break;
            case 2:
                displayMatrix(max, n, "Max");
                break;
            case 3:
                calculateNeed(need, max, allocation, n);
                displayMatrix(need, n, "Need");
                break;
            case 4:
                displayArray(available, R, "Available");
                break;
            case 5:
                isSafeState(processes, available, max, allocation, n);
                break;
            case 6:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 6);

    return 0;
}
