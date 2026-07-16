#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    pid_t pid;
    char input[100];

    printf("Enter a message: ");
    scanf("%s", input);

    pid = fork();   // create a child process

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0) {
        // Child process
        printf("\n--- Child Process ---\n");
        printf("Message: %s\n", input);
        printf("Child PID: %d\n", getpid());
        printf("Parent PID (from child): %d\n", getppid());
    }
    else {
        // Parent process
        printf("\n--- Parent Process ---\n");
        printf("Message: %s\n", input);
        printf("Parent PID: %d\n", getpid());
        printf("Child PID (from parent): %d\n", pid);
    }

    return 0;
}
