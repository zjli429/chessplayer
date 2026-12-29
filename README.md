# Chinese Checker (ESTR1002 Course Project)

Originally finished in Nov 2024. Archived in Dec 2026.
A simplified two-player Chinese Checker game implemented in C, built for
ESTR1002 *Problem Solving by Programming* (2024/2025 Term 1).
Third place winner in the course AI player tournament.

## Overview

- 8x8 board, two players (blue `#` at top-left, red `O` at bottom-right),
  six pieces each.
- Turn-based play with single-step moves, single jumps, long jumps, and
  multi-jump chains.
- Two modes: **human vs. human** (`1`) and **human vs. computer** (`2`).
- Move input is a four-digit integer `aabb`: `aa` = start cell, `bb` = end
  cell (e.g. `2161` moves from `(2,1)` to `(6,1)`).
- Win by filling the opponent's camp; draw after 100 moves each.
- More details about functions and gameplay rules as shown in project-spec-V1.pdf

## Build & Run

```bash
gcc -Wall -Wextra -o chinese_checker basic_1155233275.c
./chinese_checker
```

## How to Play

The program asks for a **mode** at startup:

- `1`  Human vs. Human
- `2`  Human vs. Computer

### Human vs. Human

Enter `1`, then players take turns entering moves as a **four-digit number**
`aabb`, where `aa` is the starting cell and `bb` is the ending cell
(e.g. `2161` moves the piece at row 2, col 1 to row 6, col 1).

Board symbols: `#` = blue, `O` = red, `.` = empty.
Blue (`#`) moves first. Invalid inputs are rejected with a message and
you'll be asked to re-enter.

### Human vs. Computer

Enter `2`, then choose who goes first:

- `1`  Computer plays first
- `2`  Human plays first

The computer picks its own moves; the human enters moves the same way as
above.

### Winning

Fill all six cells of the opponent's corner camp with your pieces to win.
After 200 total moves with no winner, the game is a draw.
