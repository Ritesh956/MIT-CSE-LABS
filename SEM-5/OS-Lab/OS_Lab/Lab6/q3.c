#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    int fd;
    char msg[] = "Hello from FIFO writer";

    fd = open("myfifo", O_WRONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    write(fd, msg, sizeof(msg));
    printf("FIFO Writer: Message sent.\n");

    close(fd);
    return 0;
}
