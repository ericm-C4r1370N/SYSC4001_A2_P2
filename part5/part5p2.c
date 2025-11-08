#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include "shared.h"

struct sembuf lock = {0, -1, 0};  // P op
struct sembuf unlock = {0, 1, 0}; // V op

int main() {
    key_t key_shm = 1234;
    key_t key_sem = 5678;
    int shmid, semid;
    shared_data *shm;

    shmid = shmget(key_shm, sizeof(shared_data), 0666);
    if (shmid < 0) { perror("shmget"); exit(1); }

    shm = (shared_data *) shmat(shmid, NULL, 0);
    if (shm == (void *) -1) { perror("shmat"); exit(1); }

    semid = semget(key_sem, 1, 0666);
    if (semid < 0) { perror("semget"); exit(1); }

    int cycle = 0; (466 KB) 

    // Wait until counter > 100
    while (1) {
        semop(semid, &lock, 1);
        int counter = shm->counter;
        semop(semid, &unlock, 1);

        if (counter > 100) break;
        printf("Process 2 waiting for counter > 100 (current: %d)\n", counter);
        fflush(stdout);
        usleep(200000);
    }

    while (1) {
        semop(semid, &lock, 1);

        if (shm->counter > 500) {
            semop(semid, &unlock, 1);
            break;
        }

        if (shm->counter % shm->multiple == 0)
            printf("Process 2 - Cycle %d - %d is a multiple of %d\n",
                   cycle, shm->counter, shm->multiple);
        else
            printf("Process 2 - Cycle %d\n", cycle);

        // Example: optionally decrement counter (comment out if not desired)
        // shm->counter--;

        semop(semid, &unlock, 1);

        cycle++;
        fflush(stdout);
        usleep(200000);
    }

    printf("Process 2 terminating.\n");

    shmdt((void *)shm);
    return 0;
}
