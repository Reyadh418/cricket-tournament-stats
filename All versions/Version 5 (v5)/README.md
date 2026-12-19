# Cricket Tournament Statistics - Version 5

**Goal:** Store many players with arrays, use output parameters, and add file I/O.

## What's new
- **Parallel arrays** (`ids`, `names`, `innings`, `runs`, `times_out`, `balls_faced`) hold up to 100 players, tracked by `player_count`.
- **Fully working menu:**
  1. Add a performance (with duplicate-ID check and validation)
  2. Batting averages for all players
  3. Strike rates for all players
  4. Search by player ID or name
  5. Top five by batting average
  6. Save & load
  7. Exit
- **Output parameter:** `find_player(..., int *found_index)` returns the match position through a pointer.
- **Sorting:** the top-five ranking uses a bubble sort. `swap_players()` swaps every array together so each player's data stays aligned.
- **File I/O:** `save_data()` and `load_data()` write and read `stats.txt` with `fprintf`/`fscanf`.

## What I learnt
- Passing arrays and pointers to functions.
- Keeping parallel arrays consistent when sorting.
- Reading and writing text files.

## Limitations
Passing six arrays to every function is clumsy and error-prone. Version 6 replaces them with a `struct`.

## Build and run
```
gcc v5-cricket-tournament-stats.c -o v5
./v5
```
Data is saved to `stats.txt` in the working directory.
