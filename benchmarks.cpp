/*
    Desc: runs some unit tests, and then runs benchmark tests, evaluating
    performance and timing of multiple algoirthms
*/
#include "islands.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <stdio.h>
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

int perform_graph_traversal(const string name, Grid &g, size_t &peak, Grid2D *g2 = nullptr) {
    if (name == "rec")
        return count_dfs_recursive(g, peak);
    if (name == "dfs")
        return count_dfs_iterative(g, peak);
    if (name == "bfs")
        return count_bfs(g, peak);
    if (name == "bfs2d" && g2 != nullptr) {
        return count_bfs_2d(*g2, peak);
    }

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

    string names[4] = {"rec", "dfs", "bfs", "bfs2d"};
    for (size_t i = 0; i < std::size(names); i++) {
        Grid copy = hand;
        int res;

        if (names[i] == "bfs2d") {
            Grid2D g2 = to_grid2d(copy);
            res = count_bfs_2d(g2, peak);
        } else {
            res = perform_graph_traversal(names[i], copy, peak);
        }

        if (res != 4) {
            printf("Test fails: %s expects 4 islands found, only found: %d\n", names[i].c_str(),
                   res);
            failures++;
        }
    }

    // Random grids tests

    int sizes[3] = {1, 10, 100};
    int densities[5] = {0, 10, 50, 90, 100};

    for (size_t s = 0; s < std::size(sizes); s++) {
        for (size_t d = 0; d < std::size(densities); d++) {
            Grid base = create_grid(sizes[s], sizes[s], densities[d], 1);

            // make some copies

            Grid a = base;
            Grid b = base;
            Grid c = base;
            Grid2D e = to_grid2d(base);

            int rec = perform_graph_traversal("rec", a, peak);
            int bfs = perform_graph_traversal("bfs", b, peak);
            int dfs = perform_graph_traversal("dfs", c, peak);
            int bfs2d = perform_graph_traversal("bfs2d", a, peak, &e);

            if (rec != bfs || bfs != dfs || rec != dfs || bfs2d != bfs) {
                printf("Test failed: Size: %d, density: %d, results: rec: %d bfs: %d dfs: %d "
                       "bfs2d: %d\n",
                       sizes[s], densities[d], rec, bfs, dfs, bfs2d);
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

int run_benchmarks(const string name, uint64_t size, int64_t density, int64_t reps) {
    Grid base = create_grid(size, size, density, 123456);

    vector<double> times;
    int islands = 0;
    size_t peak = 0;

    printf("Testing: %s with size %lu, density %lu, %lu times.\n", name.c_str(), size, density,
           reps);

    unsigned long long total_bytes = sizeof(base.cells) + base.cells.capacity() * sizeof(char);
    unsigned long long kb = total_bytes / 1024;
    unsigned long long mb = kb / 1000;

    printf("Grid size using %llu bytes, %llu KB, %llu MB.\n", total_bytes, kb, mb);

    for (int i = 0; i < reps; i++) {
        Grid g = base;
        Grid2D g2;

        if (name == "bfs2d") {
            g2 = to_grid2d(g);
        }

        double ms;

        // note: the &g2 is optional param for bfs2d, bad spaghetti code, maybe will change
        TIMING_RESULT(ms, islands = perform_graph_traversal(name, g, peak, &g2));
        times.push_back(ms);
    }

    if (islands < 0) {
        printf("Something went wrong.\n");
        return -1;
    }

    // Display results
    printf("Individual results\n");
    for (size_t i = 0; i < std::size(times); i++) {
        printf("%s took %.8lf ms\n", name.c_str(), times[i]);
    }

    // Median res
    sort(times.begin(), times.end());
    double median = times[reps / 2];
    printf("Median results for %s: %.8lf ms\n", name.c_str(), median);
    printf("Peak: %lu\n", peak);
    printf("\n");

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Not enough arguments passed.\n");
        printf("Ex usage1: %s <mode> <algorithm> <size> <density> <reps>\n", argv[0]);
        printf("Ex usage2: %s test\n", argv[0]);
        exit(-1);
    }

    printf("\n\n");
    string mode = argv[1];

    if (mode == "test" && argc == 2) {
        run_test();
        return 0;
    }

    if (argc < 6) {
        printf("Not enough arguments passed.\n");
        printf("Ex usage1: %s <mode> <algorithm> <size> <density> <reps>\n", argv[0]);
        printf("Ex usage2: %s test\n", argv[0]);
        exit(-1);
    }

    if (mode == "run" && argc == 6) {
        string name = argv[2];
        uint64_t size = atoi(argv[3]);
        uint64_t density = atoi(argv[4]);
        uint64_t reps = atoi(argv[5]);

        return run_benchmarks(name, size, density, reps);
    }

    return 0;
}
