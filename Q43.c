Write a program to create a child process using fork().The parent should goto sleep state and 
child process should begin its execution. In the child process, use execl() to execute the “ls” 
command.

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();  // Create child process

    if (pid < 0) {
        perror("fork failed");
        return 1;
    } 
    else if (pid == 0) {
        // Child process
        printf("Child process starting 'ls' command\n");
        execl("/bin/ls", "ls", NULL);

        // If execl returns, it means it failed
        perror("execl failed");
        return 1;
    } 
    else {
        // Parent process
        printf("Parent process sleeping\n");
        sleep(5);  // Sleep for 5 seconds
        printf("Parent process awake\n");

        // Optionally wait for child to finish
        wait(NULL);
    }

    return 0;
}
