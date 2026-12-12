# Monte Carlo Hex AI

A terminal-based C++ implementation of Hex with a computer opponent. The AI uses Monte Carlo simulations to estimate how often each legal move leads to a win.

## Build and play

Use a C++17 compiler such as Clang or GCC. The project uses only the C++ standard library.

```sh
c++ -std=c++17 -O2 hexProgramwithAI.cpp -o hex
./hex
```

Choose `B` or `R`, then enter a row and column separated by a space. For example, `6 6` selects the center of the 11 × 11 board. Blue moves first and connects the top and bottom edges. Red connects the left and right edges. The program rejects occupied and out-of-range cells and ends when a player connects their two edges.

## Board and winner detection

`hexProgramwithAI.cpp` contains the board, search, and terminal game loop. The board stores cells in a flat vector using the index `row * size + column`. Six relative coordinate offsets generate neighboring cells on demand.

The winner check seeds an iterative depth-first search with the player's stones on one starting edge. It follows adjacent stones of the same color and returns when it reaches the opposite edge. Each cell is visited at most once, so time and auxiliary space are both `O(n²)` on an `n × n` board.

## Monte Carlo move selection

For every empty cell, the AI places a candidate stone on a copy of the board. In each of 1,000 trials it shuffles the remaining empty cells, fills them with alternating colors starting with the opponent, and runs the winner check on the completed board. It picks the candidate with the highest fraction of AI wins. Equal scores favor the first candidate in row-major order.

With `E` empty cells and `T` trials per candidate, the worst-case time for one AI move is `O((1 + E × T) × n²)`. Each trial uses a board copy and a depth-first search. The trials run sequentially, so auxiliary space stays `O(n²)`.

## Course context

Developed while studying [C++ for C Programmers, Part B](https://www.coursera.org/learn/c-plus-plus-b), taught by Ira Pohl at the University of California, Santa Cruz.
