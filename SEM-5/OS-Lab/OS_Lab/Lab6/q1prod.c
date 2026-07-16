// producer.c
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>      // For open()
#include <sys/stat.h>   // For mkfifo()
#include <unistd.h>     // For write(), close()

#define FIFO_NAME "myfifo"

int main() {
    int fd;
    int numbers[4] = {10, 20, 30, 40};

    // Create a FIFO (named pipe) if it does not exist
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        perror("mkfifo");
        // If it already exists, that's fine, we continue
    }

    printf("[Producer] Opening FIFO for writing...\n");
    fd = open(FIFO_NAME, O_WRONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    printf("[Producer] Writing 4 integers into FIFO...\n");
    if (write(fd, numbers, sizeof(numbers)) == -1) {
        perror("write");
        close(fd);
        exit(EXIT_FAILURE);
    }

    printf("[Producer] Data written successfully.\n");

    close(fd);
    return 0;
}
