// Program 4: Sum of Even and Odd Numbers using Threads
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int *arr;
int n;
int evenSum = 0, oddSum = 0;

void* sumEven(void* param) {
    for (int i = 0; i < n; i++) {
        if (arr[i] % 2 == 0)
            evenSum += arr[i];
    }
    pthread_exit(0);
}

void* sumOdd(void* param) {
    for (int i = 0; i < n; i++) {
        if (arr[i] % 2 != 0)
            oddSum += arr[i];
    }
    pthread_exit(0);
}

int main() {
    pthread_t t1, t2;

    printf("Enter size of array: ");
    scanf("%d", &n);

    arr = (int*)malloc(n * sizeof(int));
    printf("Enter %d integers: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    pthread_create(&t1, NULL, sumEven, NULL);
    pthread_create(&t2, NULL, sumOdd, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Sum of even numbers = %d\n", evenSum);
    printf("Sum of odd numbers = %d\n", oddSum);

    free(arr);
    return 0;
}
