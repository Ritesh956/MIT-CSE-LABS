#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>

int main() {
    int shmid;
    key_t key;
    char *shm_ptr;
    pid_t pid;

    key = ftok(".", 'S');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    shmid = shmget(key, 1024, IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget");
        exit(1);
    }

    pid = fork();
    if (pid < 0) {
        perror("fork");
        shmctl(shmid, IPC_RMID, NULL);
        exit(1);
    }

    if (pid == 0) {
        shm_ptr = shmat(shmid, NULL, 0);
        if (shm_ptr == (char *) -1) {
            perror("shmat (child)");
            exit(1);
        }

        while (*shm_ptr == '\0');

        char received_char = *shm_ptr;
        char next_char;

        if (received_char == 'Z') {
            next_char = 'A';
        } else if (received_char == 'z') {
            next_char = 'a';
        } else if ((received_char >= 'A' && received_char < 'Z') || (received_char >= 'a' && received_char < 'z')) {
            next_char = received_char + 1;
        } else {
            next_char = '?';
        }
        
        *shm_ptr = next_char;

        shmdt(shm_ptr);
        exit(0);
    }
    else {
        shm_ptr = shmat(shmid, NULL, 0);
        if (shm_ptr == (char *) -1) {
            perror("shmat (parent)");
            exit(1);
        }

        *shm_ptr = '\0';

        char input_char;
        printf("Parent: Enter an English alphabet: ");
        scanf(" %c", &input_char);

        *shm_ptr = input_char;
        printf("Parent: Sent '%c' to the child.\n", *shm_ptr);

        wait(NULL);

        char reply = *shm_ptr;
        printf("Parent: Received reply '%c' from the child. ✅\n", reply);

        shmdt(shm_ptr);

        shmctl(shmid, IPC_RMID, NULL);
    }

    return 0;
}