// Program 1: Fibonacci Series using Threads
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int *fibSeries;       // Shared array
int n;                // Number of Fibonacci terms

void* generateFibonacci(void* param) {
    fibSeries[0] = 0;
    if (n > 1)
        fibSeries[1] = 1;

    for (int i = 2; i < n; i++) {
        fibSeries[i] = fibSeries[i - 1] + fibSeries[i - 2];
    }
    pthread_exit(0);
}

int main() {
    pthread_t thread;

    printf("Enter number of Fibonacci terms: ");
    scanf("%d", &n);

    fibSeries = (int*)malloc(n * sizeof(int));

    pthread_create(&thread, NULL, generateFibonacci, NULL);
    pthread_join(thread, NULL);

    printf("Fibonacci Series: ");
    for (int i = 0; i < n; i++)
        printf("%d ", fibSeries[i]);
    printf("\n");

    free(fibSeries);
    return 0;
}
