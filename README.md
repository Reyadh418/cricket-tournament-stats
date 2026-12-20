# Cricket Tournament Statistics

> *"Runs, wickets, and an average that will divide by zero the first time you run it."*

A command-line tournament statistics management system designed to track cricket player performances, compute key batting metrics, handle domain-specific mathematical edge cases, and utilize recursive algorithms for analysis.

---

## 👥 Group Information

- **Group:** Group 7
- **Group Name:** Team Undefined

| Name | ID | Status |
| :--- | :--- | :--- |
| MD REYAD HASAN | 2633449 | Working |
| MAHMUDUL HASAN | 2632565 | Working |
| IFTEDAR RAHMAN AFIF | 2621942 | Dropped |
| MD AHONAF TAZWAR | 2621754 | Dropped |
| MAHIM AHMED | 2631589 | Dropped |

---

## 📋 Data Structure (`Player` Struct — Version 6)

Each player entry in `Player team[MAX_PLAYERS]` unifies batting and bowling attributes (supporting batsmen, bowlers, and all-rounders):

| Field | Type | Category | Description |
| :--- | :--- | :--- | :--- |
| **Player ID** | `int` | Identity | Unique positive identifier for the player |
| **Name** | `char[50]` | Identity | Full name of the player |
| **Innings** | `int` | Batting | Number of innings batted |
| **Runs** | `int` | Batting | Total runs scored |
| **Times Out** | `int` | Batting | Total dismissals |
| **Balls Faced** | `int` | Batting | Total deliveries faced |
| **Bowling Innings** | `int` | Bowling | Number of innings bowled |
| **Wickets** | `int` | Bowling | Total wickets taken |
| **Runs Conceded** | `int` | Bowling | Total runs given while bowling |
| **Balls Bowled** | `int` | Bowling | Total legal deliveries bowled |

---

## 🎯 Features & Menu Options (Version 6 Plan)

### Authentication & Dynamic Per-User Persistence
- **Login & Registration (`users.txt`)** — Authenticate with a validated `user_id` (`[A-Za-z0-9_-]`) and `djb2`-hashed password.
- **Dynamic User Data Files (`stats_<userid>.txt`)** — Automatically creates (with a self-documenting 10-column header line) and loads the active user's dedicated `.txt` file, isolating multiple users on the same device while remaining backward-compatible with 6-column Version 5 records.
- **Logout / Switch User** — Save the active session, clear in-memory records, and switch accounts without restarting the program.

### Tournament Menu Operations
1. **Add a Performance** — Input and validate player batting and bowling match statistics into a unified `Player` struct.
2. **Batting Metrics** — Display batting averages and strike rates across players.
3. **Bowling Metrics** — Display overs bowled (`balls / 6 . balls % 6`), wickets, runs conceded, and economy rates.
4. **Full Player Roster (Paginated)** — Browse all batters, bowlers, and all-rounders `10` per page (`[N]` Next, `[P]` Prev, `[S]` Inline Search, `[0]` Back) using fixed-width single-line formatting.
5. **Search by Player** — Look up full player cards by ID or name using pointer output parameters (`int *found_index`).
6. **Expanded Top Five Leaderboards** — Rank eligible players on a non-destructive copy by:
   - **Batsmen:** Batting Average, Strike Rate, or Total Runs (descending)
   - **Bowlers:** Wickets Taken (descending) or Economy Rate (ascending — lowest first)
7. **Highest Individual Score (Recursive)** — Find the highest run total across the roster recursively.
8. **Save & Load** — Persist or reload `stats_<userid>.txt` manually, plus automatic save on Logout or Exit.

---

## 🧮 Computations & Formulas

- **Batting Average**:
  $$\text{Batting Average} = \frac{\text{Runs}}{\text{Times Out}}$$
  *Example:* $248\text{ runs} \div 9\text{ outs} \rightarrow 27.56$

- **Strike Rate**:
  $$\text{Strike Rate} = \frac{\text{Runs}}{\text{Balls Faced}} \times 100$$

- **Bowling Economy Rate**:
  $$\text{Economy Rate} = \frac{\text{Runs Conceded} \times 6}{\text{Balls Bowled}}$$
  *Example:* $36\text{ runs conceded} \text{ in } 27\text{ balls } (4.3\text{ overs}) \rightarrow 8.00$

---

## ⚠️ Important Considerations & Pitfalls

### 1. Division by Zero (Undefined Metrics & Leaderboard Filtering)
* **Batting Average (`times_out == 0`)**: In cricket statistics, the batting average for an undefeated batsman is **undefined** (neither $0$ nor $\infty$). Display `Undefined` without crashing and exclude `times_out == 0` from Top 5 Batting Average rankings.
* **Strike Rate (`balls_faced == 0`) & Economy Rate (`balls_bowled == 0`)**: Display `N/A` and exclude `balls_bowled == 0` from Top 5 Bowling Economy rankings so pure batsmen do not appear with a false `0.00` economy.

### 2. Integer Division & Cricket Decimal-Overs Traps
* **Integer Division Pitfall**: Evaluating `runs / times_out` where both operands are integers truncates the fractional part (`248 / 9` yields `27` instead of `27.56`). Cast operands explicitly to `double`.
* **Cricket Overs Pitfall**: `4.3` overs means $4$ overs and $3$ balls ($27$ balls = $4.5$ overs), **not** $4.3$ decimal overs. Store `balls_bowled` as an `int`, compute economy via `(runs_conceded * 6.0) / balls_bowled`, and display overs as `balls_bowled / 6` and `balls_bowled % 6`.

---

## 🔁 Algorithmic Requirements

- **Recursive Maximum**:
  Implement a recursive algorithm (`find_highest_runs_recursive`) to find the **highest score over a slice of the `Player` array**.

---

## 📄 License

This project is licensed under the [MIT License](LICENSE).
