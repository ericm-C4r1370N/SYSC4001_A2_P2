#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include "shared.h"

int main() {
    key_t key = 1234; // Same key
    int shmid;
    shared_data *shm;

    // Get existing shared memory
    shmid = shmget(key, sizeof(shared_data), 0666);
    if (shmid < 0) {
        perror("shmget");
        exit(1);
    }

    // Attach shared memory
    shm = (shared_data *) shmat(shmid, NULL, 0);
    if (shm == (void *) -1) {
        perror("shmat");
        exit(1);
    }

    int cycle = 0;

    // Wait until counter > 100
    while (shm->counter <= 100) {
        printf("Process 2 waiting for counter > 100 (current: %d)\n", shm->counter);
        fflush(stdout);
        usleep(200000);
    }

    while (shm->counter <= 500) {
        if (shm->counter % shm->multiple == 0) {
            printf("Process 2 - Cycle %d - %d is a multiple of %d\n", 
                    cycle, shm->counter, shm->multiple);
        } else {
            printf("Process 2 - Cycle %d\n", cycle);
        }

        cycle++;
        fflush(stdout);
        usleep(200000);
    }

    printf("Process 2: Shared counter exceeded 500. Terminating.\n");

    // Detach shared memory
    shmdt((void *)shm);

    return 0;
}
