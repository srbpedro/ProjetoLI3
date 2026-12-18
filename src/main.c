#include "BatchExecution.h"
#include "InteractiveExecution.h"
#include <stdio.h>
#include <time.h>

void hint(void) {
    printf("Interactive mode:  (empty)\n"
           "Batch mode:        <dataset directory> <input filename> \n"
           "Batch mode (test): <dataset directory> <input filename> <expected results directory>\n"
    );
}

int main(int argc, char *argv[]) {
    
    printf("Args received: ");
    for(int i=0; i<argc; i++) printf("%s ", argv[i]);
    puts("");

    clock_t start, end;

    switch (argc) {
        
        case 1: {
            InteractiveExecution();
            break;
        }

        case 3:
        case 4: {
            start = clock();
            BatchExecution(argv[1], argv[2], (argc==4) ? argv[3] : NULL);
            end = clock();
        
            printf("Batch execution completed in %.5f seconds!\n",
                ((double) (end-start)) / CLOCKS_PER_SEC
            );
            break;
        }
        
        default: {
            hint();
            break;
        }
    }

    return 0;
}
