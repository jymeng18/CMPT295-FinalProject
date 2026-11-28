# Ex1
perf stat -e cache-references,cache-misses,page-faults ./bench_O3 run dfs 5000 90 1

# Ex2:
perf stat -e branches,branch-misses ./bench_O3 run bfs 5000 10 1
