// consumer.c
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>      // For open()
#include <sys/stat.h>   // For mkfifo()
#include <unistd.h>     // For read(), close()

#define FIFO_NAME "myfifo"

int main() {
    int fd;
    int numbers[4];

    // Open the FIFO for reading
    printf("[Consumer] Opening FIFO for reading...\n");
    fd = open(FIFO_NAME, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    printf("[Consumer] Reading 4 integers from FIFO...\n");
    if (read(fd, numbers, sizeof(numbers)) == -1) {
        perror("read");
        close(fd);
        exit(EXIT_FAILURE);
    }

    printf("[Consumer] Data received: ");
    for (int i = 0; i < 4; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    close(fd);
    return 0;
}
