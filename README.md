# Circuit Cascade

A terminal puzzle game in C++. Rotate and swap wire tiles to connect the source to the batteries. Each circuit scores, its wires are replaced, and new circuits can cascade. Reach the target before your moves run out.

## Features

- Three levels with their own layout, moves, target and hints
- Rotate (`R`) and swap (`S`) tiles, with a coloured board
- Cascade scoring, with the multiplier rising to x3
- Hints (`H`) and a top-five high-score table saved to `highscores.txt`

## Build and run

Needs a C++11 compiler (g++, Apple clang, or MSVC) and a terminal that shows colour.

```bash
g++ -std=c++11 -Wall PH3_RollNo_Name.cpp -o circuit_cascade
./circuit_cascade
```

On Windows, run `circuit_cascade.exe`.

## Commands

| Command | Effect | Uses a move |
| --- | --- | --- |
| `R row col` | Turn a tile a quarter turn | Yes |
| `S row col U/D/L/R` | Swap a tile with its neighbour | Yes |
| `H` | Show a hint | No |
| `HELP` | Show the command list | No |
| `Q` | Quit the level (score not saved) | No |

## Scoring

Each circuit scores: powered wire tiles x 10 x multiplier, plus 100 per powered battery. The multiplier is the cascade stage, up to 3. A win adds 10 points per move left.
