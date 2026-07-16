#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    int status;

    pid = fork();   // Create a child process

    if (pid < 0) {
        // fork failed
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0) {
        // Child process
        printf("Child process started (PID: %d)\n", getpid());
        sleep(3);  // simulate work
        printf("Child process finished\n");
        exit(0);   // exit child
    }
    else {
        // Parent process
        printf("Parent waiting for child (PID: %d)...\n", pid);
        wait(&status);   // Block until child finishes
        printf("Child completed, parent continues.\n");
    }

    return 0;
}
