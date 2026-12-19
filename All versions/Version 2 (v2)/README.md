# Cricket Tournament Statistics - Version 2

**Goal:** Variables, user input and arithmetic.

## What's new
- Reads player ID, name, innings, runs, times out and balls faced using `scanf`.
- Calculates **batting average** (`runs / times_out`) and **strike rate** (`runs / balls * 100`).
- Displays the result as a formatted table with two decimal places (`%.2f`).

## Problem solved
Integer division drops decimals (e.g. `248 / 9` gives `27`). Casting one operand to `double` before dividing keeps the fractional part.

## What I learnt
- Declaring variables and reading input with `scanf`.
- Type casting and floating-point output formatting.

## Limitations
- Handles a single player and no menu.
- No input validation: `times_out = 0` or `balls_faced = 0` causes division by zero.
- The name is read with `%s`, so it cannot contain spaces.

## Build and run
```
gcc v2-cricket-tournament-stats.c -o v2
./v2
```
