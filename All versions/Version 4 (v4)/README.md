# Cricket Tournament Statistics - Version 4

**Goal:** Interactivity, input validation and cricket domain rules.

## What's new
- **Menu loop:** the program keeps running until the user chooses Exit.
- **`switch` dispatch:** each menu option triggers its own action.
- **Input validation:** loops re-ask for invalid values (e.g. negative runs, `times_out` greater than `innings`).
- **Division-by-zero rules:**
  - Batting average is shown as `Undefined` when the player has never been out.
  - Strike rate is shown as `N/A` when no balls were faced.

## What I learnt
- Using `while`/`do-while` loops and `switch` for menu-driven programs.
- Validating input before using it.
- Handling edge cases that follow from the problem domain.

## Limitations
Only one player's record is held in memory, and data is lost when the program exits. Version 5 addresses this with arrays and file storage.

## Build and run
```
gcc v4-cricket-tournament-stats.c -o v4
./v4
```
