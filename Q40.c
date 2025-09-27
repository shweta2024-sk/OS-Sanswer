 Write a program to find the execution time taken for execution of a given set of instructions 
(use clock() function) 

#include <stdio.h>
#include <time.h>

int main() {
    clock_t start, end;
    double cpu_time_used;

    start = clock();

    // The instructions whose execution time you want to measure
    // Example: a simple loop doing some computation
    long long sum = 0;
    for(long long i = 0; i < 100000000; i++) {
        sum += i;
    }

    end = clock();

    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("Execution time: %f seconds\n", cpu_time_used);
    printf("Sum: %lld\n", sum);  // Just to prevent optimization removing the loop

    return 0;
}
