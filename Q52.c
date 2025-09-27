 Write a C program to accept the number of process and resources and find the need matrix 
content and display it. 

#include <stdio.h>

int main() {
    int n, m;  // n = number of processes, m = number of resources
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter number of resources: ");
    scanf("%d", &m);

    int max[n][m], allocation[n][m], need[n][m];

    printf("Enter Max matrix:\n");
    for (int i = 0; i < n; i++) {
        printf("Process %d: ", i+1);
        for (int j = 0; j < m; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    printf("Enter Allocation matrix:\n");
    for (int i = 0; i < n; i++) {
        printf("Process %d: ", i+1);
        for (int j = 0; j < m; j++) {
            scanf("%d", &allocation[i][j]);
        }
    }

    // Calculate Need matrix
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
            if (need[i][j] < 0) {
                printf("Error: Allocation cannot be more than Max for process %d resource %d\n", i+1, j+1);
                return 1;
            }
        }
    }

    // Display Need matrix
    printf("\nNeed Matrix:\n");
    for (int i = 0; i < n; i++) {
        printf("Process %d: ", i+1);
        for (int j = 0; j < m; j++) {
            printf("%d ", need[i][j]);
        }
        printf("\n");
    }

    return 0;
}
