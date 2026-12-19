# Cricket Tournament Statistics - Version 3

**Goal:** Modularisation using functions.

## What's new
The Version 2 code is split into separate functions, so `main()` reads like an outline:

| Function | Purpose |
|---|---|
| `print_banner()` / `print_line()` | Display header and table separators |
| `calc_average()` | Batting average |
| `calc_strike_rate()` | Strike rate |
| `display_player_stats()` | Prints the formatted record |

## What I learnt
- Writing function prototypes, parameters and return values.
- Separating input, calculation and output.
- Reusing code instead of repeating it.

## Limitations
- Still a single player and a single run of the program.
- The player name is stored as one character (an initial).
- No validation, so a division by zero is still possible.

## Build and run
```
gcc v3-cricket-tournament-stats.c -o v3
./v3
```
