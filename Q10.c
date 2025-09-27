Write a program to illustrate the concept of orphan process ( Using fork() and sleep())


#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }

    if (pid == 0) {
        // Child process
        printf("Child process started.\n");
        printf("Child PID: %d, Parent PID: %d\n", getpid(), getppid());

        sleep(5);  // Sleep to let parent exit and create orphan

        printf("After parent exits:\n");
        printf("Child PID: %d, New Parent PID (should be 1 - init): %d\n", getpid(), getppid());

        printf("Child process exiting.\n");
    } else {
        // Parent process
        printf("Parent process PID: %d, Child PID: %d\n",
