CXXFLAGS = -std=c++17 -Wall -Wpedantic -march=haswell

all: bench_O0 bench_O1 bench_O3

bench_O0: benchmarks.cpp islands.cpp islands.h
	g++ $(CXXFLAGS) -O0 -o bench_O0 benchmarks.cpp islands.cpp

bench_O1: benchmarks.cpp islands.cpp islands.h
	g++ $(CXXFLAGS) -O1 -o bench_O1 benchmarks.cpp islands.cpp

bench_O3: benchmarks.cpp islands.cpp islands.h
	g++ $(CXXFLAGS) -O3 -o bench_O3 benchmarks.cpp islands.cpp

test: all
	./bench_O0 test
	./bench_O1 test
	./bench_O3 test

asm: islands.cpp islands.h
	g++ $(CXXFLAGS) -O3 -S -o islands_O3.s islands.cpp

clean:
	rm -f bench_O0 bench_O1 bench_O3 islands_O3.s results.csv

