// Q2: Readers-Writers Problem using Semaphores
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t mutex, wrt;
int readcount = 0;
int data = 0; // shared resource

void *reader(void *arg) {
    int id = *(int *)arg;
    while (1) {
        sem_wait(&mutex);
        readcount++;
        if (readcount == 1)
            sem_wait(&wrt); // first reader locks writer
        sem_post(&mutex);

        printf("Reader %d reads data = %d\n", id, data);
        sleep(1);

        sem_wait(&mutex);
        readcount--;
        if (readcount == 0)
            sem_post(&wrt); // last reader unlocks writer
        sem_post(&mutex);
        sleep(1);
    }
}

void *writer(void *arg) {
    int id = *(int *)arg;
    while (1) {
        sem_wait(&wrt);
        data++;
        printf("Writer %d writes data = %d\n", id, data);
        sem_post(&wrt);
        sleep(2);
    }
}

int main() {
    pthread_t rtid[3], wtid[2];
    sem_init(&mutex, 0, 1);
    sem_init(&wrt, 0, 1);

    int rids[3] = {1, 2, 3};
    int wids[2] = {1, 2};

    for (int i = 0; i < 3; i++)
        pthread_create(&rtid[i], NULL, reader, &rids[i]);
    for (int i = 0; i < 2; i++)
        pthread_create(&wtid[i], NULL, writer, &wids[i]);

    for (int i = 0; i < 3; i++)
        pthread_join(rtid[i], NULL);
    for (int i = 0; i < 2; i++)
        pthread_join(wtid[i], NULL);

    sem_destroy(&mutex);
    sem_destroy(&wrt);
    return 0;
}
