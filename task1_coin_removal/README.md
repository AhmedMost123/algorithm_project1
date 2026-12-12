# Task 1 - Coin Removal (Greedy)

A row of coins, each H or T. You can take any heads-up coin off the table, and the coins that were
next to it in the original row get flipped. Gaps never close. The question is which rows can be
emptied, and in what order.

A row can be emptied if and only if it has an odd number of heads. The greedy solver always removes
the leftmost heads-up coin, which clears any odd row in a single left-to-right pass in Θ(n) time.



## Layout

```
src/coin_removal.hpp     removeCoins() and replayMoves() declarations
src/coin_removal.cpp     Greedy solver + move-replay verifier
src/main.cpp             CLI runner that reads test files and prints move-by-move replays
tests/                   Test input files used in the report
```

## Build

Any C++17 compiler works. With g++:

```
g++ -std=c++17 -O2 -Wall -o coins src/main.cpp src/coin_removal.cpp

```

or just run `build.bat` on Windows.

## Run

```
./coins tests/test1_odd_heads.txt
./coins -q tests/test4_longer_row.txt
```

`-q` skips the replay and only prints the answer. With no file argument the program reads stdin.

## Input format

Example:

```
2
5
T H T H H
6
THHTHH
```

Indices in the output are zero-based. `flips` is the order in which coins are removed.
