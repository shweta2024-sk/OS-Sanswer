//Create a child process using fork(), display parent and child process id. Child process will 
display the message “Hello World” and the parent process should display “Hi”. 

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        // fork failed
        perror("Fork failed");
        return 1;
    }

    if (pid == 0) {
        // Child process
        printf("Child Process: Hello World\n");
        printf("Child PID: %d\n", getpid());
    } else {
        // Parent process
        printf("Parent Process: Hi\n");
        printf("Parent PID: %d\n", getpid());
    }

    return 0;
}
