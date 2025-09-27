 Write a program to illustrate the concept of orphan process (Using fork() and sleep()) 

 #include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        // Fork failed
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        // Child process
        printf("Child process started. PID = %d, Parent PID = %d\n", getpid(), getppid());

        // Sleep to let parent terminate first
        sleep(5);

        // After parent terminates, parent PID should change to init (usually 1)
        printf("After parent terminates, Child PID = %d, New Parent PID = %d (init process adopts child)\n",
               getpid(), getppid());
    } else {
        // Parent process
        printf("Parent process PID = %d, created child PID = %d\n", getpid(), pid);
        printf("Parent is exiting immediately to make child an orphan.\n");
        // Parent terminates immediately
        return 0;
    }

    return 0;
}
