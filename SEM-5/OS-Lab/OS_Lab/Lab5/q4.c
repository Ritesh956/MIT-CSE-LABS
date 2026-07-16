#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0) {
        // Child process
        printf("Child process (PID %d) exiting...\n", getpid());
        exit(0);   // immediately terminate
    }
    else {
        // Parent process
        printf("Parent process (PID %d) sleeping, child PID = %d\n", getpid(), pid);
        sleep(30);   // keep parent alive for 30 seconds
        printf("Parent exiting now...\n");
    }
    return 0;
}
