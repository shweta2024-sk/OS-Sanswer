 Write the program to calculate minimum number of resources needed to avoid 
deadlock. 

#include <stdio.h>

int main() {
    int n; // Number of processes
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int maxDemand[n];
    printf("Enter maximum demand of each process:\n");
    for (int i = 0; i < n; i++) {
        printf("Process %d: ", i+1);
        scanf("%d", &maxDemand[i]);
    }

    int sumMaxDemand = 0;
    int maxDemandProcess = maxDemand[0];
    for (int i = 0; i < n; i++) {
        sumMaxDemand += maxDemand[i];
        if (maxDemand[i] > maxDemandProcess)
            maxDemandProcess = maxDemand[i];
    }

    int minResources = sumMaxDemand - (n - 1);
    if (minResources < maxDemandProcess)
        minResources = maxDemandProcess;

    printf("Minimum number of resources needed to avoid deadlock = %d\n", minResources);

    return 0;
}
