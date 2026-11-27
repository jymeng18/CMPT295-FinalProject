/*
    Desc: runs some unit tests, and then runs benchmark tests, evaluating
    performance and timing of multiple algoirthms
*/
#include "islands.h"
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <string>

using namespace std;

// Timing macro, reference: CMPT295 Dr.Baker Labs
#define TIMING_RESULT(RESULT_MS, CODE)                                                             \
    500 do {                                                                                       \
        struct timespec start, end;                                                                \
        clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &start);                                           \
        CODE;                                                                                      \
        clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &end);                                             \
        RESULT_MS = ((end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9) * 1000;    \
    }                                                                                              \
    while (0)

int perform_graph_traversal(const string name, Grid &g, size_t &peak) {
    if (name == "rec")
        return count_dfs_recursive(g, peak);
    if (name == "dfs")
        return count_dfs_iterative(g, peak);
    if (name == "bfs")
        return count_bfs(g, peak);

    return -1;
}

void run_test() {
    int failures = 0;
    size_t peak;

    Grid hand;
    hand.w = 4;
    hand.h = 4;

    //   1 1 0 0
    //   0 0 0 1
    //   1 0 0 1
    //   0 0 1 0
    hand.cells = {1, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 0, 0, 1, 0};

    string names[3] = {"rec", "dfs", "bfs"};
    for (int i = 0; i < 3; i++) {
        Grid copy = hand;
        int res = perform_graph_traversal(names[i], copy, peak);
        if (res != 4) {
            printf("Test fails: %s expects 4 islands found, only found: %d\n", names[i].c_str(),
                   res);
            failures++;
        }
    }

    // Random grids tests

    int sizes[3] = {1, 10, 100};
    int densities[5] = {0, 10, 50, 90, 100};

    for (int s = 0; s < std::size(sizes); s++) {
        for (int d = 0; d < std::size(densities); d++) {
            Grid base = create_grid(sizes[s], sizes[s], densities[d], 1);

            // make some copies

            Grid a = base;
            Grid b = base;
            Grid c = base;

            int rec = perform_graph_traversal("rec", a, peak);
            int bfs = perform_graph_traversal("bfs", b, peak);
            int dfs = perform_graph_traversal("dfs", c, peak);

            if (rec != bfs || bfs != dfs || rec != dfs) {
                printf("Test failed: Size: %d, density: %d, results: %d %d %d\n", sizes[s],
                       densities[d], rec, bfs, dfs);
                failures++;
            }
        }
    }

    if (failures == 0)
        printf("All test passes\n");
    else
        printf("Tests failed: %d\n", failures);

    return;
}

int run_benchmarks(const string name, int size, int density, int reps) { return -1; }

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Not enough arguments passed.\n");
        printf("Ex usage1: %s <mode> <algorithm> <size> <density> <reps>\n", argv[0]);
        printf("Ex usage2: %s test\n", argv[0]);
        exit(-1);
    }

    string mode = argv[1];

    if (mode == "test")
        run_test();

    if (mode == "run" && argc == 6) {
        string name = argv[2];
        int size = atoi(argv[3]);
        int density = atoi(argv[4]);
        int reps = atoi(argv[5]);

        return run_benchmarks(name, size, density, reps);
    }

    return 0;
}
