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
