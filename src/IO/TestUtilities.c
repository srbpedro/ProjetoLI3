#include <stdio.h>
#include <sys/resource.h>
#include <sys/types.h>
#include "FileUtilities.h"

double TestUtilities_getResultDiffRatio(const char * const resultsDir, const char * const expectedDir, const char * const inputFilename) {

    FILE * inputFile = FileUtilities_Read_openFile(".", inputFilename);
    uint N = FileUtilities_countLines(inputFile);
    uint different = 0;

    char filename[128] = "";
    char filepathA[128] = "";
    char filepathB[128] = "";
    
    for (uint i=1; i<N; i++) {
    
        sprintf(filename, "command%d_output.txt", i);
        sprintf(filepathA, "%s/%s", expectedDir, filename);
        sprintf(filepathB, "%s/%s", resultsDir, filename);

        FILE * expected = FileUtilities_Read_openFile(expectedDir, filename);
        FILE * result   = FileUtilities_Read_openFile(resultsDir, filename);
        
        int diffLine = 0, diffCol = 0;
        bool difference = FileUtilities_diff(expected, result, &diffLine, &diffCol);

        if (difference) {
            different++;
            printf(
                "^[ln %d, col %d] \n"
                "\033[32m" "%s" "\033[0m" "\n"
                "\033[31m" "%s" "\033[0m" "\n\n",
                diffLine, diffCol, filepathA, filepathB);
        }
    }

    double diffRatio = (double)different/(int)N;
    //printf("Total difference: %.3f%%\n", diffRatio * 100);

    return diffRatio;
}


#ifdef __APPLE__
    #define KILOBYTE_FACTOR 1024
#else
    #define KILOBYTE_FACTOR 1
#endif

long TestUtilities_getPeakMemKilobytes() {

    struct rusage r_usage;
    getrusage(RUSAGE_SELF, &r_usage);
    return r_usage.ru_maxrss * KILOBYTE_FACTOR;
}
