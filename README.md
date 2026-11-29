# CMPT295-FinalProject
SFU CMPT295 Final Project

# Number of Islands: DFS vs BFS

Benchmarks several ways to solve "Number of Islands" on large random grids.

## Build
```
make bench_O3
make bench_O0
make clean
```

## Run
```
./bench_O3 test
./bench_O3 run <variant> <size> <density> <reps>
```

| Argument | Meaning |
|---|---|
| `variant` | `rec` (recursive DFS), `dfs` (iterative DFS), `bfs`, `bfs2d` (BFS on `vector<vector<char>>`) |
| `size` | grid is size x size |
| `density` | percent of land cells, 0 to 100 |
| `reps` | number of timed runs (the median is reported) |

Example (5000 x 5000 grid, 55% land, 10 runs):
```
./a.out run bfs 5000 55 10
```

## Notes
- `rec` needs a big call stack. Run `ulimit -s unlimited` first, and avoid very large grids.
- Cache and branch counters:
```
perf stat -e cache-references,cache-misses,branches,branch-misses ./a.out run bfs 5000 90 1
```

## Credits
This README.md is written with the help of AI Copilot
