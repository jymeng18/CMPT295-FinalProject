#include <vector>

/*
    This is a 2d grid that will hold either "0" or "1" in each cell,
*/
struct Grid {
    int w;
    int h;
    std::vector<char> cells;
};

Grid create_grid(int w, int h, int density_percent, int seed);

// peak is for trakcing largest stack/queue sizes seen, mainly for benchmark data
int count_dfs_recursive(Grid &g, size_t &peak);
int count_dfs_iterative(Grid &g, size_t &peak);
int count_bfs(Grid &g, size_t &peak);
