// Q4: Sleeping Barber Problem
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define CHAIRS 3

sem_t customers;   // waiting customers count
sem_t barber;      // barber ready or not
sem_t accessSeats; // mutex for seats

int freeSeats = CHAIRS;

void *barberFunc(void *arg) {
    while (1) {
        sem_wait(&customers);    // wait for a customer
        sem_wait(&accessSeats);  // acquire access to modify seats
        freeSeats++;             // one seat gets free
        sem_post(&barber);       // barber ready
        sem_post(&accessSeats);
        printf("Barber cutting hair...\n");
        sleep(2);                // cutting takes time
    }
}

void *customerFunc(void *arg) {
    int id = *(int *)arg;
    sem_wait(&accessSeats);
    if (freeSeats > 0) {
        freeSeats--;
        printf("Customer %d waiting. Free seats: %d\n", id, freeSeats);
        sem_post(&customers);
        sem_post(&accessSeats);
        sem_wait(&barber); // wait for barber
        printf("Customer %d getting haircut.\n", id);
        sleep(3);
        printf("Customer %d done.\n", id);
    } else {
        sem_post(&accessSeats);
        printf("Customer %d leaving (no seat).\n", id);
    }
}

int main() {
    pthread_t b, c[10];
    sem_init(&customers, 0, 0);
    sem_init(&barber, 0, 0);
    sem_init(&accessSeats, 0, 1);

    pthread_create(&b, NULL, barberFunc, NULL);

    int ids[10];
    for (int i = 0; i < 10; i++) {
        ids[i] = i + 1;
        pthread_create(&c[i], NULL, customerFunc, &ids[i]);
        sleep(1);
    }

    pthread_join(b, NULL);
    for (int i = 0; i < 10; i++)
        pthread_join(c[i], NULL);

    sem_destroy(&customers);
    sem_destroy(&barber);
    sem_destroy(&accessSeats);
    return 0;
}
