Write a program to create a child process using fork().The parent should goto sleep state and 
child process should begin its execution. In the child process, use execl() to execute the “ls” 
command.

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>

int main() {
    pid_t pid = fork();  // Create a child process

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }

    if (pid == 0) {
        // Child process
        printf("Child process executing 'ls' command:\n");
        execl("/bin/ls", "ls", (char *)NULL);

        // If execl fails
        perror("execl failed");
        exit(1);
    } else {
        // Parent process
        printf("Parent process going to sleep...\n");
        sleep(10);  // Sleep for 10 seconds
        printf("Parent process woke up.\n");
    }

    return 0;
}
