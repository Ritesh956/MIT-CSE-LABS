#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc > 1 && strcmp(argv[1], "child") == 0) {
        // --- This part runs when exec loads with "child" argument ---
        printf("Child process (exec'd) started, PID = %d\n", getpid());
        sleep(2);
        printf("Child process (exec'd) finished.\n");
        return 0;
    }

    // --- This part runs when you start ./prog normally ---
    pid_t pid;
    int status;

    pid = fork();
    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0) {
        // Child process: exec same program with "child" arg
        execl("./prog", "prog", "child", NULL);

        // If exec fails
        perror("execl failed");
        exit(1);
    }
    else {
        // Parent process
        printf("Parent waiting for child (PID: %d)...\n", pid);
        wait(&status);
        printf("Child completed, parent continues.\n");
    }

    return 0;
}
