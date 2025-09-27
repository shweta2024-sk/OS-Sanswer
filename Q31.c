 Create a child process using fork(), display parent and child process id. Child process will 
display the message “Hello World” and the parent process should display “Hi”. 


#include <stdio.h>
#include <unistd.h>   // For fork()
#include <sys/types.h> // For pid_t

int main() {
    pid_t pid;

    pid = fork();  // Create a child process

    if (pid < 0) {
        // Fork failed
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        // Child process
        printf("Child process: Hello World! PID = %d\n", getpid());
    } else {
        // Parent process
        printf("Parent process: Hi! PID = %d, Child PID = %d\n", getpid(), pid);
    }

    return 0;
}
