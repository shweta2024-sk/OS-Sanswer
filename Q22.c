 Write a C program to accept the number of process and resources and find the need matrix 
content and display it.

#include <stdio.h>

int main() {
    int n, r;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter number of resource types: ");
    scanf("%d", &r);

    int allocation[n][r], max[n][r], need[n][r];

    printf("Enter Allocation matrix:\n");
    for(int i = 0; i < n; i++) {
        printf("Process %d: ", i);
        for(int j = 0; j < r; j++) {
            scanf("%d", &allocation[i][j]);
        }
    }

    printf("Enter Max matrix:\n");
    for(int i = 0; i < n; i++) {
        printf("Process %d: ", i);
        for(int j = 0; j < r; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    // Calculate Need = Max - Allocation
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < r; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    printf("\nNeed Matrix:\n");
    for(int i = 0; i < n; i++) {
        printf("Process %d: ", i);
        for(int j = 0; j < r; j++) {
            printf("%d ", need[i][j]);
        }
        printf("\n");
    }

    return 0;
}
