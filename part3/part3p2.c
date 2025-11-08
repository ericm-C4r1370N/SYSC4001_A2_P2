#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int counter = 0;
    int cycle = 0;

    while (counter >= -500) {  // Run until counter hits limit
        if (counter % 3 == 0) {
            printf("Process 2 - Cycle number: %d is a multiple of 3\n", cycle, counter);
        } else {
            printf("Process 2 - Cycle number: %d\n", cycle);
        }
        counter--;  
        cycle++;
        fflush(stdout);
        usleep(100000);
    }

    printf("Process 2 reached counter < -500, terminating.\n");
    return 0;
}
