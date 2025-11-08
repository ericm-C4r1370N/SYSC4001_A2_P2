#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "shared.h"

// Semaphore ops
struct sembuf lock = {0, -1, 0};  // P op
struct sembuf unlock = {0, 1, 0}; // V op

int main() {
    key_t key_shm = 1234;
    key_t key_sem = 5678;
    int shmid, semid;
    shared_data *shm;

    // Create shared memory
    shmid = shmget(key_shm, sizeof(shared_data), IPC_CREAT | 0666);
    if (shmid < 0) { perror("shmget"); exit(1); }

    shm = (shared_data *) shmat(shmid, NULL, 0);
    if (shm == (void *) -1) { perror("shmat"); exit(1); }

    // Initialize shared memory
    shm->multiple = 3;
    shm->counter = 0;

    // Create semaphore
    semid = semget(key_sem, 1, IPC_CREAT | 0666);
    if (semid < 0) { perror("semget"); exit(1); }

    // Initialize semaphore to 1
    semctl(semid, 0, SETVAL, 1);

    // Fork to create P2
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }
    else if (pid == 0) {
        execl("./p2", "process2", NULL);
        perror("execl failed");
        exit(1);
    }
    else {
        int cycle = 0;
        while (1) {
            // Lock semaphore
            semop(semid, &lock, 1);

            if (shm->counter > 500) {
                semop(semid, &unlock, 1);
                break;
            }

            if (shm->counter % shm->multiple == 0)
                printf("Process 1 - Cycle %d - %d is a multiple of %d\n",
                        cycle, shm->counter, shm->multiple);
            else
                printf("Process 1 - Cycle %d\n", cycle);

            shm->counter++; 

            // Unlock semaphore
            semop(semid, &unlock, 1);

            cycle++;
            fflush(stdout);
            usleep(200000); 
        }

        printf("Process 1 terminating.\n");

        wait(NULL); // Wait for P2

        // Cleanup
        shmdt((void *)shm);
        shmctl(shmid, IPC_RMID, NULL);
        semctl(semid, 0, IPC_RMID);
    }

    return 0;
}
