# Snake Arena

A command-driven multi-snake arena simulation in C++ implemented without STL containers for core game structures. Uses a dynamically allocated 2D board, doubly linked lists for snake bodies, and singly linked lists for turn order and a live sorted leaderboard.

## Key Features
- Custom data structures: `Board` (2D dynamic `char**`), `SnakeBody` (doubly linked list with move semantics and in-place `reverse` / `splitAt`), and `Leaderboard` (sorted singly linked list)
- Multi-snake mechanics: food growth, tail chasing, body biting (splitting opponent tails into food), and head-on length collisions
- Command interface: `INIT_BOARD`, `WALL`, `FOOD`, `SPAWN`, `TURN`, `REVERSE`, `TICK`, `PRINT_BOARD`, `PRINT_SNAKES`, `PRINT_LEADERBOARD`

## How to Compile and Run

```bash
g++ -std=c++17 -Wall -Wextra *.cpp -o SnakeArena
./SnakeArena inputs/<input_file>