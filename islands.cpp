#include "islands.h"
#include <queue>
#include <random>
using namespace std;

const int DIRS[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

Grid create_grid(int w, int h, int density_percent, int seed) {
    Grid g;
    g.w = w;
    g.h = h;
    g.cells.resize(w * h);

    mt19937 rng = mt19937(seed);

    // makeshift "randomizer", if dp = 90, you have much higher chance for an
    // grid filled with a lot more 1's then 0's
    for (int i = 0; i < w * h; i++) {
        if ((int)(rng() % 100) < density_percent)
            g.cells[i] = 1;
        else
            g.cells[i] = 0;
    }

    return g;
}

// Recursive DFS

// DFS Iteratively

// BFS w/ Queue

int count_bfs(Grid &g, size_t &peak) {
    queue<int> q;

    int islands = 0;
    peak = 0;

    for (int i = 0; i < g.h * g.w; i++) {
        if (g.cells[i] == 0)
            continue; // no need to run bfs on water

        islands++;
        g.cells[i] = 0; // mark as visitied;
        q.push(i);

        while (!q.empty()) {
            if (q.size() > peak) {
                peak = q.size();
            }

            int cell = q.front();

            int r = cell / g.w;
            int c = cell % g.w;

            for (int dir = 0; dir < 4; dir++) {
                int dr = r + DIRS[dir][0];
                int dc = c + DIRS[dir][1];

                if (dr < 0 || dr >= g.h || dc < 0 || dc >= g.w)
                    continue;

                // formula: row * width + col = idx
                if (g.cells[dr * g.w + dc] == 1) {
                    g.cells[dr * g.w + dc] = 0;
                    q.push(dr * g.w + dc);
                }
            }
        }
    }

    return islands;
}
