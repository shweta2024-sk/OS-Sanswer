//Q. 1 Creating a child process using the command exec(). Note down process ids of the parent and the child processes, check whether the control is given back to the parent after the child process terminates.

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        // Child process
        printf("Child process PID: %d\n", getpid());
        printf("Child executing 'ls' command using exec()\n");

        // Replace child process with ls command
        execl("/bin/ls", "ls", "-l", NULL);

        // If execl returns, it means it failed
        perror("execl failed");
        return 1;
    } else {
        // Parent process
        printf("Parent process PID: %d\n", getpid());
        printf("Waiting for child to finish...\n");

        wait(NULL);  // wait for child to terminate

        printf("Child terminated. Control returned to parent.\n");
    }

    return 0;
}
