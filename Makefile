CXX ?= g++
FLAGS = -O2 -std=c++17 -Wall -Wextra

all: run

build:
	mkdir -p build

run: build
	$(CXX) $(FLAGS) src/run_all.cpp -o build/run_all
	./build/run_all

bench: build
	$(CXX) $(FLAGS) -DMODE_TIME src/bench.cpp -o build/bench_time
	$(CXX) $(FLAGS) -DMODE_COUNT src/bench.cpp -o build/bench_count
	ulimit -s unlimited && ./build/bench_count > results/raw-count.csv && ./build/bench_time > results/raw-time.csv
	python3 charts/make_charts.py
