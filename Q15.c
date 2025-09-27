Q.2 partially implement the Menu driven Banker's algorithm for accepting Allocation, Max from 
user. 
a) Accept Available 
b) Display Allocation, Max 
c) Find Need and display It, 
d) Display Available Consider the system with 3 resources types A,B, and C with 7,2,6 instances 
respectively. 
Consider the following snapshot: 
 
Answer the following questions: 
a) Display the contents of Available array? 
b) Is there any deadlock? Print the message
ChatGPT said:

Sure! Here's a partial implementation of a


#include <stdio.h>
#include <stdbool.h>

#define MAX_PROCESSES 10
#define RESOURCES 3

int n; // number of processes

int allocation[MAX_PROCESSES][RESOURCES];
int max[MAX_PROCESSES][RESOURCES];
int need[MAX_PROCESSES][RESOURCES];
int available[RESOURCES];

// Function prototypes
void acceptData();
void displayAllocationMax();
void calculateNeed();
void displayNeed();
void displayAvailable();
bool isSafe();

int main() {
    int choice;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    while (1) {
        printf("\n--- Banker's Algorithm Menu ---\n");
        printf("1. Accept Available resources\n");
        printf("2. Accept Allocation and Max matrices\n");
        printf("3. Display Allocation and Max matrices\n");
        printf("4. Calculate and Display Need matrix\n");
        printf("5. Display Available resources\n");
        printf("6. Check for deadlock (Safe State Check)\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Available resources (A B C): ");
                for (int i = 0; i < RESOURCES; i++) {
                    scanf("%d", &available[i]);
                }
                break;
            case 2:
                acceptData();
                break;
            case 3:
                displayAllocationMax();
                break;
            case 4:
                calculateNeed();
                displayNeed();
                break;
            case 5:
                displayAvailable();
                break;
            case 6:
                if (isSafe()) {
                    printf("System is in safe state. No deadlock.\n");
                } else {
                    printf("System is NOT in safe state. Deadlock may occur.\n");
                }
                break;
            case 7:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

void acceptData() {
    printf("Enter Allocation matrix (each row for a process, 3 resources A B C):\n");
    for (int i = 0; i < n; i++) {
        printf("Process P%d: ", i);
        for (int j = 0; j < RESOURCES; j++) {
            scanf("%d", &allocation[i][j]);
        }
    }

    printf("Enter Max matrix (each row for a process, 3 resources A B C):\n");
    for (int i = 0; i < n; i++) {
        printf("Process P%d: ", i);
        for (int j = 0; j < RESOURCES; j++) {
            scanf("%d", &max[i][j]);
        }
    }
}

void displayAllocationMax() {
    printf("\nAllocation Matrix:\n");
    printf("P\\R  A B C\n");
    for (int i = 0; i < n; i++) {
        printf("P%d    ", i);
        for (int j = 0; j < RESOURCES; j++) {
            printf("%d ", allocation[i][j]);
        }
        printf("\n");
    }

    printf("\nMax Matrix:\n");
    printf("P\\R  A B C\n");
    for (int i = 0; i < n; i++) {
        printf("P%d    ", i);
        for (int j = 0; j < RESOURCES; j++) {
            printf("%d ", max[i][j]);
        }
        printf("\n");
    }
}

void calculateNeed() {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < RESOURCES; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }
}

void displayNeed() {
    printf("\nNeed Matrix:\n");
    printf("P\\R  A B C\n");
    for (int i = 0; i < n; i++) {
        printf("P%d    ", i);
        for (int j = 0; j < RESOURCES; j++) {
            printf("%d ", need[i][j]);
        }
        printf("\n");
    }
}

void displayAvailable() {
    printf("\nAvailable Resources: ");
    for (int i = 0; i < RESOURCES; i++) {
        printf("%d ", available[i]);
    }
    printf("\n");
}

// Banker's Algorithm Safety check
bool isSafe() {
    int work[RESOURCES];
    bool finish[MAX_PROCESSES] = { false };

    // Initialize work = available
    for (int i = 0; i < RESOURCES; i++) {
        work[i] = available[i];
    }

    calculateNeed();

    int count = 0;

    while (count < n) {
        bool found = false;
        for (int p = 0; p < n; p++) {
            if (!finish[p]) {
                bool canAllocate = true;
                for (int r = 0; r < RESOURCES; r++) {
                    if (need[p][r] > work[r]) {
                        canAllocate = false;
                        break;
                    }
                }
                if (canAllocate) {
                    for (int r = 0; r < RESOURCES; r++) {
                        work[r] += allocation[p][r];
                    }
                    finish[p] = true;
                    found = true;
                    count++;
                }
            }
        }
        if (!found) {
            // No process could be allocated
            return false;
        }
    }
    return true;
}
