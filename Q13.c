Q.1 Write a program that demonstrates the use of nice () system call. After a child process is started using fork (), assign higher priority to the child using nice () system call.

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/resource.h>
#include <stdlib.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }

    if (pid == 0) {
        // Child process
        printf("Child PID: %d, Original nice value: %d\n", getpid(), nice(0));

        // Try to increase priority (decrease nice by 5)
        int ret = setpriority(PRIO_PROCESS, 0, -5);
        if (ret == -1) {
            perror("setpriority failed");
        }

        printf("Child PID: %d, New nice value: %d\n", getpid(), nice(0));

        for (int i = 0; i < 5; i++) {
            printf("Child working...\n");
            sleep(1);
        }
    } else {
        // Parent process
        printf("Parent PID: %d\n", getpid());
        for (int i = 0; i < 5; i++) {
            printf("Parent working...\n");
            sleep(1);
        }
    }

    return 0;
}
