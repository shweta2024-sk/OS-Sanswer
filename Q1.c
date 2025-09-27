//Write a program that demonstrates the use of nice() system call. After a child process is started 
using fork(), assign higher priority to the child using nice() system call. 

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

    if (pid == 0) {  // Child process
        // Set higher priority for child by decreasing nice value by 5
        if (nice(-5) == -1 && errno != 0) {
            perror("nice failed");
        } else {
            printf("Child process with PID %d has higher priority (nice value changed)\n", getpid());
        }

        for (int i = 0; i < 5; i++) {
            printf("Child working... iteration %d\n", i+1);
            sleep(1);
        }
    } else {  // Parent process
        printf("Parent process with PID %d running with default priority\n", getpid());

        for (int i = 0; i < 5; i++) {
            printf("Parent working... iteration %d\n", i+1);
            sleep(1);
        }

        wait(NULL);
    }

    return 0;
}
