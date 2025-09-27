Write a program to create a child process using fork().The parent should goto sleep state and 
child process should begin its execution. In the child process, use execl() to execute the “ls” 
command

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        // Fork failed
        perror("fork failed");
        return 1;
    } else if (pid == 0) {
        // Child process
        printf("Child process (PID: %d) executing 'ls' command:\n", getpid());
        execl("/bin/ls", "ls", NULL);

        // If execl returns, it must have failed
        perror("execl failed");
        return 1;
    } else {
        // Parent process
        printf("Parent process (PID: %d) going to sleep...\n", getpid());
        sleep(10);  // sleep for 10 seconds
        printf("Parent process waking up.\n");

        // Optionally wait for child to finish
        wait(NULL);
    }

    return 0;
}
