#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int counter = 0;
    int cycle = 0;

    while (1) {
        if (counter % 3 == 0) {
            printf("Process 2 - Cycle number: %d, %d is a multiple of 3\n", cycle, counter);
        } else {
            printf("Process 2 - Cycle number: %d\n", cycle);
        }
        counter--;      
        cycle++;
        fflush(stdout);
        sleep(1);       
    }

    return 0;
}
