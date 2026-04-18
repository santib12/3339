# Cache Simulator

This program simulates a word-addressed cache with configurable total entries and associativity. It reads space-separated memory references from an input file and writes one `HIT` or `MISS` result per address to `cache_sim_output`.

## Build

```sh
g++ -std=c++17 -Wall -Wextra -pedantic -o cache_sim cache_sim.cpp
```

## Run

```sh
./cache_sim <num_entries> <associativity> <input_file>
```

Example:

```sh
./cache_sim 4 2 input_example
```

## Output

The simulator writes results to `cache_sim_output` with one line per input address in this format:

```text
ADDR : HIT
ADDR : MISS
```
