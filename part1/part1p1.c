#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>   // for fork() and sleep()
#include <sys/types.h> // for pid_t

int main() {
    pid_t pid;

    // Create child
    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    } 
    else if (pid == 0) {
        // Child 
        int counter = 0;
        while (1) {
            printf("Child process (PID %d): counter = %d\n", getpid(), counter++);
            fflush(stdout);  
            sleep(1);
        }
    } 
    else {
        // Parent
        int counter = 0;
        while (1) {
            printf("Parent process (PID %d): counter = %d\n", getpid(), counter++);
            fflush(stdout);
            sleep(1);        
        }
    }

    return 0;
}
