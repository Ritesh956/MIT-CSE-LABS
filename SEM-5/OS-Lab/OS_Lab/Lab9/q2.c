// Program 2: Summation using Threads
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int sum;  // Shared variable

void* findSum(void* param) {
    int n = *(int*)param;
    sum = 0;
    for (int i = 0; i <= n; i++)
        sum += i;

    pthread_exit(0);
}

int main() {
    pthread_t thread;
    int n;

    printf("Enter a non-negative integer: ");
    scanf("%d", &n);

    pthread_create(&thread, NULL, findSum, &n);
    pthread_join(thread, NULL);

    printf("Sum of first %d numbers = %d\n", n, sum);
    return 0;
}
