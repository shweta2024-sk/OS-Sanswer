Write a program that demonstrates the use of nice() system call. After a child process is 
started using fork(), assign higher priority to the child using nice() system call. 

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <stdlib.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    } 
    else if (pid == 0) {
        // Child process
        printf("Child process PID: %d\n", getpid());

        // Try to increase priority (decrease nice value by 5)
        int ret = nice(-5);
        if (ret == -1 && errno != 0) {
            perror("nice failed (try running as root to increase priority)");
        } else {
            printf("Child process new nice value: %d\n", ret);
        }

        // Simulate some work
        for (int i = 0; i < 5; i++) {
            printf("Child working...\n");
            sleep(1);
        }
    } 
    else {
        // Parent
