// Program 3: Prime Numbers using Threads
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

struct Range {
    int start;
    int end;
};

void* generatePrimes(void* param) {
    struct Range* range = (struct Range*)param;
    printf("Prime numbers between %d and %d are:\n", range->start, range->end);

    for (int num = range->start; num <= range->end; num++) {
        if (num < 2) continue;
        bool isPrime = true;
        for (int j = 2; j * j <= num; j++) {
            if (num % j == 0) {
                isPrime = false;
                break;
            }
        }
        if (isPrime)
            printf("%d ", num);
    }
    printf("\n");
    pthread_exit(0);
}

int main() {
    pthread_t thread;
    struct Range range;

    printf("Enter starting number: ");
    scanf("%d", &range.start);
    printf("Enter ending number: ");
    scanf("%d", &range.end);

    pthread_create(&thread, NULL, generatePrimes, &range);
    pthread_join(thread, NULL);

    return 0;
}
