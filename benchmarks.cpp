/*
    Desc: runs some unit tests, and then runs benchmark tests, evaluating
    performance and timing of multiple algoirthms
*/
#include "islands.h"
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;

// Timing macro, reference: CMPT295 Dr.Baker Labs
#define TIMING_RESULT(RESULT_MS, CODE)                                                             \
    do {                                                                                           \
        struct timespec start, end;                                                                \
        clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &start);                                           \
        CODE;                                                                                      \
        clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &end);                                             \
        RESULT_MS = ((end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9) * 1000;    \
    } while (0)

int run_test() { return -1; }

int run_benchmarks() { return -1; }

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Not enough arguments passed.\n");
        exit(-1);
    }

    string mode = argv[1];
    if (mode == "test")
        return run_test();
    if (mode == "run" && argc == 6)
        return run_benchmarks();

    return 0;
}
