#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include "shared.h"

int main() {
    key_t key = 1234; // Shared memory key
    int shmid;
    shared_data *shm;

    // Create shared memory
    shmid = shmget(key, sizeof(shared_data), IPC_CREAT | 0666);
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

    // Initialize shared memory
    shm->multiple = 3;  
    shm->counter = 0;

    // create P2
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0) {
        // exec P2
        execl("./p2", "process2", NULL);
        perror("execl failed");
        exit(1);
    }
    else {
        int cycle = 0;

        while (shm->counter <= 500) {
            if (shm->counter % shm->multiple == 0) {
                printf("Process 1 - Cycle %d - %d is a multiple of %d\n", 
                        cycle, shm->counter, shm->multiple);
            } else {
                printf("Process 1 - Cycle %d\n", cycle);
            }

            shm->counter++; 
            cycle++;
            fflush(stdout);
            usleep(200000);
        }

        printf("Process 1: Shared counter exceeded 500. Terminating.\n");

        // Wait for child to finish
        wait(NULL);

        // Detach and remove shared memory
        shmdt((void *)shm);
        shmctl(shmid, IPC_RMID, NULL);
    }

    return 0;
}
