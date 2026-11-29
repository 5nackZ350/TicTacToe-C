# ⭕❌ C Tic-Tac-Toe

A console tic-tac-toe game in **C** with two modes: **two players** or **play against the computer**. Includes a scoreboard and replay.

## Features

- Two-player mode or single-player vs computer
- Computer AI: wins if it can → blocks your win → takes the centre → corners → sides
- Input validation (rejects letters, out-of-range numbers and taken cells)
- Win / draw detection
- Running score across multiple rounds

## Build & run

Requires `gcc` (or any C11 compiler).

```bash
make            # or: gcc -Wall -Wextra -std=c11 -o tictactoe tictactoe.c
./tictactoe
```

## Example

```
 1 | 2 | 3
---+---+---
 4 | X | 6
---+---+---
 7 | 8 | O

Player X, choose a cell (1-9):
```

## How the logic works

- The board is a flat `char[9]`; empty cells show their number so you know what to type.
- A static table `LINES[8][3]` holds all 8 winning lines. `check_winner()` just loops over it.
- `winning_move()` *tries* each free cell for a player, checks for a win, then undoes it. The computer uses this to both win and block.

## C concepts practised

| Concept | Where |
|---|---|
| Arrays and 2D lookup tables | `board`, `LINES` |
| Functions and `static` scope | whole program |
| Loops, `switch`-free game flow | `play_game()` |
| Safe input (`fgets` + `strtol`) | `read_move()` |
| Simple game AI / try-and-undo technique | `winning_move()`, `computer_move()` |
| Pseudo-randomness (`rand`, `srand`) | `computer_move()` |

## Ideas for next steps

- Unbeatable AI with minimax
- Larger boards (4×4, 5×5)
- Let the player choose X or O and who goes first
- Colour output with ANSI codes
