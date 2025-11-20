#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t forks[5];
pthread_mutex_t mutex;

void *filosofo(void *arg) {
    int id = *(int *)arg;
    int left_fork = id;
    int right_fork = (id + 1) % 5;

    while (1) {
        printf("Filosofo %d: Pensando...\n", id);
        sleep(1);

        pthread_mutex_lock(&mutex);

        pthread_mutex_lock(&forks[left_fork]);
        pthread_mutex_lock(&forks[right_fork]);

        pthread_mutex_unlock(&mutex);

        printf("Filosofo %d: COMENDO! (com hashis %d e %d)\n", id, left_fork, right_fork);
        sleep(1);

        pthread_mutex_unlock(&forks[left_fork]);
        pthread_mutex_unlock(&forks[right_fork]);
    }

    return NULL;
}

int main() {
    pthread_t filosofos[5];
    int ids[5];

    pthread_mutex_init(&mutex, NULL);
    for (int i = 0; i < 5; i++) {
        pthread_mutex_init(&forks[i], NULL);
    }

    printf("=== Jantar dos Filosofos Iniciado ===\n");

    for (int i = 0; i < 5; i++) {
        ids[i] = i;
        if (pthread_create(&filosofos[i], NULL, filosofo, &ids[i]) != 0) {
            perror("Falha ao criar thread");
            return 1;
        }
    }

    for (int i = 0; i < 5; i++) {
        pthread_join(filosofos[i], NULL);
    }

    for (int i = 0; i < 5; i++) {
        pthread_mutex_destroy(&forks[i]);
    }
    pthread_mutex_destroy(&mutex);

    return 0;
}