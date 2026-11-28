/*
Desc: basic BFS/DFS soln implementations for Num of Islands Leetcode 121 problem
Reference: LeetCode & NeetCode
*/

#include "islands.h"
#include <cstdint>
#include <queue>
#include <random>
#include <vector>
using namespace std;

const int DIRS[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

Grid create_grid(int64_t w, int64_t h, int density_percent, int seed) {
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

Grid2D to_grid2d(const Grid &g) {
    Grid2D g2;
    g2.w = g.w;
    g2.h = g.h;
    g2.cells.assign(g.h, vector<char>(g.w));
    for (int r = 0; r < g.h; r++)
        for (int c = 0; c < g.w; c++)
            g2.cells[r][c] = g.cells[r * g.w + c];
    return g2;
}

// Recursive DFS
void fill_recursive(Grid &g, int r, int c, size_t depth, size_t &peak) {
    if (r < 0 || r >= g.h || c < 0 || c >= g.w)
        return;
    if (g.cells[r * g.w + c] != 1)
        return;

    // mark visited
    g.cells[r * g.w + c] = 0;

    if (depth > peak)
        peak = depth; // benchmarking info

    for (int dir = 0; dir < 4; dir++) {
        int dr = r + DIRS[dir][0];
        int dc = c + DIRS[dir][1];

        fill_recursive(g, dr, dc, depth + 1, peak);
    }

    return;
}

int count_dfs_recursive(Grid &g, size_t &peak) {
    int islands = 0;
    peak = 0;

    for (int r = 0; r < g.h; r++) {
        for (int c = 0; c < g.w; c++) {
            if (g.cells[r * g.w + c] == 1) {
                // run our dfs on it
                islands++;
                fill_recursive(g, r, c, 1, peak);
            }
        }
    }
    return islands;
}

// DFS Iteratively
int count_dfs_iterative(Grid &g, size_t &peak) {

    int islands = 0;
    peak = 0;
    vector<int> stack;

    for (int i = 0; i < g.w * g.h; i++) {
        if (g.cells[i] == 0)
            continue;

        islands++;

        g.cells[i] = 0;
        stack.push_back(i);

        while (!stack.empty()) {
            if (stack.size() > peak)
                peak = stack.size();

            int cell = stack.back();
            stack.pop_back();

            int r = cell / g.w;
            int c = cell % g.w;

            for (int dir = 0; dir < 4; dir++) {
                int dr = r + DIRS[dir][0];
                int dc = c + DIRS[dir][1];
                if (dr < 0 || dr >= g.h || dc < 0 || dc >= g.w)
                    continue;
                if (g.cells[dr * g.w + dc] == 1) {
                    g.cells[dr * g.w + dc] = 0;
                    stack.push_back(dr * g.w + dc);
                }
            }
        }
    }

    return islands;
}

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
            q.pop();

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

int count_bfs_2d(Grid2D &g, size_t &peak) {
    peak = 0;
    int islands = 0;
    queue<pair<int, int>> q;

    for (int i = 0; i < g.h; i++) {
        for (int j = 0; j < g.w; j++) {
            if (g.cells[i][j] == 0)
                continue;

            islands++;
            g.cells[i][j] = 0;
            q.push({i, j});

            while (!q.empty()) {
                if (q.size() > peak)
                    peak = q.size();

                pair<int, int> cur = q.front();
                q.pop();

                for (int d = 0; d < 4; d++) {
                    int r = cur.first + DIRS[d][0];
                    int c = cur.second + DIRS[d][1];
                    if (r < 0 || r >= g.h || c < 0 || c >= g.w)
                        continue;
                    if (g.cells[r][c] == 1) {
                        g.cells[r][c] = 0;
                        q.push({r, c});
                    }
                }
            }
        }
    }
    return islands;
}
