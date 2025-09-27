 Write a program to create a child process using fork().The parent should goto sleep state and 
child process should begin its execution. In the child process, use execl() to execute the “ls” 
command.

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
        // Child process executes "ls"
        printf("Child process (PID %d) executing ls command:\n", getpid());
        execl("/bin/ls", "ls", NULL);
        // If execl fails:
        perror("execl failed");
        exit(1);
    } else {
        // Parent process sleeps
        printf("Parent process (PID %d) going to sleep for 5 seconds.\n", getpid());
        sleep(5);
        printf("Parent process woke up.\n");
    }

    return 0;
}
