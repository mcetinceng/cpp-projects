# Outbreak Simulation & Triage System

A C++ epidemic contact-tracing and risk-triage simulation built with custom multi-way contact trees and an order-statistic AVL tree. Models daily disease spread, quarantine cascades, isolation policies, and dynamic risk rankings across residence, work, and school networks.

## Data Structures & Architecture
- **`ContactTree` (`GroupNode`)**: Left-child / right-sibling general trees for Residence (`R`), Work (`W`), and School (`S`) hierarchies. Maintains subtree population, infected, free-infected, and home-quarantined counters, supporting exposure calculation, quarantine cascades, and member transfers.
- **`TriageAVL` (`TriageNode`)**: Self-balancing AVL tree ordered by `(risk descending, personId ascending)` and augmented with subtree sizes for $O(\log n)$ `rank`, `kth`, and `top(k)` queries.
- **`Outbreak`**: Orchestrates configuration loading, daily simulation (`ADVANCE`), state transitions (`INFECT`, `ISOLATE`, `RELEASE`, `ISOLATE_TOP`, `MOVE`), manual/automatic quarantines (`QUARANTINE`, `LIFT`), and hypothetical quarantine impact analysis (`IMPACT`).

## How to Compile and Run

Build with `make` (or CMake):
```bash
make
```
## Run a single scenario:

```bash
make run SCENARIO=tests/01_sample
# Generated outputs are written to out/
```

## Run all test scenarios against expected outputs:
```bash
make test
make clean
```

## Direct execution:
```bash
./bin/outbreak <config.txt> <network.txt> <people.txt> <commands.txt> <log.txt> <current_network.txt> <current_triage.txt>
```