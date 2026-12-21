# RailYard — Train Shunting Simulator & Planner

A C++ rail yard simulation and automated train-assembly planner implemented without STL containers. Uses custom dynamic data structures to simulate wagon movements across arrival, siding, loop, and departure tracks, and generates move plans to assemble outgoing trains in order.

## Data Structures & Architecture
- **`WagonStack`**: Dynamically resizing array-based LIFO stack (Rule of Three) representing yard sidings.
- **`WagonQueue`**: Dynamically resizing circular-array FIFO queue (Rule of Three) representing the arrival and loop tracks.
- **`Yard` & `Dispatcher`**: Enforces track capacities and movement rules, executing command files (`YARD`, `TRAIN`, `MOVE`, `PRINT`).
- **`Planner` & `MoveList`**: Automated shunting planners producing move sequences:
  - `--rookie`: Parks all wagons onto sidings, then digs them out in departure order.
  - `--greedy`: Prioritizes direct departures and selects sidings by top-wagon ordering.
  - `--plan`: Hybrid strategy using a loop-aware heuristic (`mainLine`) and bucket-partitioned routing (`longHaul`) for large trains.
## How to Compile and Run

Build with `make` (or directly with `g++`):
```bash
make
# or: g++ -O2 -std=c++11 -Wall -Wextra *.cpp -o RailYard
```

## Run command simulation mode:
```bash
./RailYard tests/inputs/<command_file>
```
## Run automated planner mode:
```bash
./RailYard --plan benchmarks/main01.txt
./RailYard --greedy benchmarks/main01.txt
./RailYard --rookie benchmarks/small01.txt
```
## Run test suites and benchmarks (Linux / macOS / WSL / Git Bash):
```bash
make test       # Compare simulator outputs with tests/outputs
make greedy     # Verify greedy planner against benchmarks/greedy_plans
make benchmark  # Evaluate and validate planTrain move counts on main & long sets
make clean      # Remove compiled binaries and temporary files
```