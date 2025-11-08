#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid;

    // Fork to create child (p2)
    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    } 
    else if (pid == 0) {
        // launch p2
        execl("./p2", "process2", NULL);
        // handle failure
        perror("execl failed");
        exit(1);
    } 
    else {
        // Parent 
        int counter = 0;
        int cycle = 0;

        while (1) {
            if (counter % 3 == 0) {
                printf("Process 1 - Cycle number: %d, %d is a multiple of 3\n", cycle, counter);
            } else {
                printf("Process 1 - Cycle number: %d\n", cycle);
            }
            counter++;      
            cycle++;        
            fflush(stdout);
            sleep(1);       
        }
    }

    return 0;
}
