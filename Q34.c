Write a program to illustrate the concept of orphan process ( Using fork() and 
sleep())

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0) {
        // Child process
        printf("Child started. PID = %d, Parent PID = %d\n", getpid(), getppid());

        // Sleep for 10 seconds to keep running after parent dies
        sleep(10);

        printf("Child after sleep. PID = %d, Parent PID = %d (should be 1 if orphaned)\n", getpid(), getppid());
    }
    else {
        // Parent process
        printf("Parent PID = %d, Child PID = %d\n", getpid(), pid);

        // Parent exits immediately
        printf("Parent exiting...\n");
        exit(0);
    }

    return 0;
}
