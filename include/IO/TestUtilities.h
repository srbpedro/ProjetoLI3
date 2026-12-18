#ifndef TEST_UTILITIES_H
#define TEST_UTILITIES_H

double TestUtilities_getResultDiffRatio(const char * const resultsDir, const char * const expectedDir, const char * const inputFilename);
long   TestUtilities_getPeakMemKilobytes();

#endif
