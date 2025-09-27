Q.2 Partially implement the Menu driven Banker's algorithm for accepting Allocation, Max from 
user. 
a) Accept Available 
b) Display Allocation, Max 
c) Find Need and display It, 
d) Display Available Consider the system with 3 resources types A,B, and C with 7,2,6 instances 
respectively. 
Consider the following snapshot: 
 
 
#include <stdio.h>

#define RESOURCES 3

void acceptAvailable(int available[RESOURCES]) {
    printf("Enter Available instances of resources A, B, C:\n");
    for (int i = 0; i < RESOURCES; i++) {
        scanf("%d", &available[i]);
    }
}

void displayMatrix(const char *name, int matrix[][RESOURCES], int n) {
    printf("%s Matrix:\n", name);
    printf("P\\R\tA\tB\tC\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t", i);
        for (int j = 0; j < RESOURCES; j++) {
            printf("%d\t", matrix[i][j]);
        }
        printf("\n");
    }
}

void calculateNeed(int need[][RESOURCES], int max[][RESOURCES], int allocation[][RESOURCES], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < RESOURCES; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }
}

void displayAvailable(int available[RESOURCES]) {
    printf("Available Resources:\n");
    printf("A: %d  B: %d  C: %d\n", available[0], available[1], available[2]);
}

int main() {
    int n;  // Number of processes

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int allocation[n][RESOURCES];
    int max[n][RESOURCES];
    int need[n][RESOURCES];
    int available[RESOURCES];

    // Input Allocation matrix
    printf("Enter Allocation matrix (Processes x Resources A B C):\n");
    for (int i = 0; i < n; i++) {
        printf("Process P%d: ", i);
        for (int j = 0; j < RESOURCES; j++) {
            scanf("%d", &allocation[i][j]);
        }
    }

    // Input Max matrix
    printf("Enter Max matrix (Processes x Resources A B C):\n");
    for (int i = 0; i < n; i++) {
        printf("Process P%d: ", i);
        for (int j = 0; j < RESOURCES; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    int choice;
    do {
        printf("\n--- Banker's Algorithm Menu ---\n");
        printf("1. Accept Available resources\n");
        printf("2. Display Allocation and Max matrices\n");
        printf("3. Calculate and display Need matrix\n");
        printf("4. Display Available resources\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                acceptAvailable(available);
                break;
            case 2:
                displayMatrix("Allocation", allocation, n);
                displayMatrix("Max", max, n);
                break;
            case 3:
                calculateNeed(need, max, allocation, n);
                displayMatrix("Need", need, n);
                break;
            case 4:
                displayAvailable(available);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 5);

    return 0;
}
