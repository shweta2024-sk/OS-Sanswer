1 Write a program to find the execution time taken for execution of a given set of instructions 
(use clock() 
function)

#include <stdio.h>
#include <time.h>

int main() {
    clock_t start_time, end_time;
    double total_time;

    // Start the clock
    start_time = clock();

    // ---- Begin instructions to be timed ----
    long long sum = 0;
    for (long long i = 0; i < 100000000; i++) {
        sum += i;
    }
    // ---- End instructions to be timed ----

    // End the clock
    end_time = clock();

    // Calculate total time in seconds
    total_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("Execution time: %f seconds\n", total_time);
    printf("Sum: %lld\n", sum);

    return 0;
}
