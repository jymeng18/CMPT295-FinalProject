#include <cstdint>
#include <vector>
using namespace std;
/*
    This is a flattened out 2d grid that will hold either "0" or "1" in each cell,
*/
struct Grid {
    int64_t w;
    int64_t h;
    vector<char> cells;
};

struct Grid2D {
    int64_t w;
    int64_t h;
    vector<vector<char>> cells;
};

Grid create_grid(int64_t w, int64_t h, int density_percent, int seed);
Grid2D to_grid2d(const Grid &g);

// peak is for trakcing largest stack/queue sizes seen, mainly for benchmark data
int count_dfs_recursive(Grid &g, size_t &peak);
int count_dfs_iterative(Grid &g, size_t &peak);
int count_bfs(Grid &g, size_t &peak);
int count_bfs_2d(Grid2D &g, size_t &peak);
