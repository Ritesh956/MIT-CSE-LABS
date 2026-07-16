#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct msg_buffer {
    long msg_type;
    char msg_text[100];
};

int isPalindrome(char *num) {
    int len = strlen(num);
    for (int i = 0; i < len / 2; i++) {
        if (num[i] != num[len - i - 1]) return 0;
    }
    return 1;
}

int main() {
    struct msg_buffer message;
    key_t key;
    int msgid;

    // Generate same key
    key = ftok("progfile", 65);

    // Access the message queue
    msgid = msgget(key, 0666 | IPC_CREAT);

    // Receive message of type 1
    msgrcv(msgid, &message, sizeof(message), 1, 0);

    printf("Receiver: Number received → %s\n", message.msg_text);

    if (isPalindrome(message.msg_text))
        printf("Receiver: Number is Palindrome \n");
    else
        printf("Receiver: Number is NOT Palindrome \n");

    // Destroy the message queue
    msgctl(msgid, IPC_RMID, NULL);

    return 0;
}
