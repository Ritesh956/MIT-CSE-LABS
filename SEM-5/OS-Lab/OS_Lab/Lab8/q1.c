// Q1: Producer-Consumer (Producer can produce at most 10 items more than consumer)
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX 20
int buffer[MAX];
int in = 0, out = 0;
int produced = 0, consumed = 0;

sem_t mutex, full, empty, limit;

void *producer(void *arg) {
    int item;
    while (1) {
        item = produced + 1;
        sem_wait(&empty);
        sem_wait(&limit); // ensure producer not ahead of consumer by >10
        sem_wait(&mutex);

        buffer[in] = item;
        printf("Produced: %d\n", item);
        in = (in + 1) % MAX;
        produced++;

        sem_post(&mutex);
        sem_post(&full);
        sleep(1);
    }
}

void *consumer(void *arg) {
    int item;
    while (1) {
        sem_wait(&full);
        sem_wait(&mutex);

        item = buffer[out];
        out = (out + 1) % MAX;
        consumed++;
        printf("Consumed: %d\n", item);

        sem_post(&mutex);
        sem_post(&empty);
        sem_post(&limit); // allow producer to produce again
        sleep(2);
    }
}

int main() {
    pthread_t p, c;
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, MAX);
    sem_init(&full, 0, 0);
    sem_init(&limit, 0, 10); // producer can produce only 10 ahead of consumer

    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);

    pthread_join(p, NULL);
    pthread_join(c, NULL);

    sem_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);
    sem_destroy(&limit);
    return 0;
}
