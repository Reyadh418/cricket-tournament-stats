# Version 6 — Implementation Instructions, File Specifications & Developer Notes

> **Companion Visual Guide:** See **[README.md](./README.md)** in this folder for all 7 ISO 5807 program flowchart PNGs and 6 Mermaid architecture/sequence/state diagrams.

This document provides the complete engineering blueprint for implementing **Version 6 (V6)** of the Cricket Tournament Statistics Tracker in standard C (`<stdio.h>`, `<string.h>`, `<ctype.h>`) without platform-specific headers.

---

## Table of Contents

1. [Recommended Incremental Build Order (7 Milestones)](#1-recommended-incremental-build-order-7-milestones)
2. [Core Data Structure Specification (`Player` Struct)](#2-core-data-structure-specification-player-struct)
3. [File Format Specifications (`users.txt` & `stats_<userid>.txt`)](#3-file-format-specifications-userstxt--stats_useridtxt)
4. [Mathematical Formulas, Sentinels & Cricket Notation Rules](#4-mathematical-formulas-sentinels--cricket-notation-rules)
5. [Subsystem Implementation Instructions & C Idioms](#5-subsystem-implementation-instructions--c-idioms)
   - [5.1 Safe Console Input Mixing (`scanf` + `fgets`)](#51-safe-console-input-mixing-scanf--fgets)
   - [5.2 Authentication, `user_id` Validation & `djb2` Password Hashing](#52-authentication-user_id-validation--djb2-password-hashing)
   - [5.3 Dynamic Per-User File Auto-Creation & V5 Backward-Compatible Loader](#53-dynamic-per-user-file-auto-creation--v5-backward-compatible-loader)
   - [5.4 Expanded Top 5 Leaderboards (Non-Destructive `pool[]` Filter + Asc/Desc Sort)](#54-expanded-top-5-leaderboards-non-destructive-pool-filter--ascdesc-sort)
   - [5.5 Paginated Full Player Roster with Inline Search](#55-paginated-full-player-roster-with-inline-search)
   - [5.6 Recursive Highest Score (`find_highest_runs_recursive`)](#56-recursive-highest-score-find_highest_runs_recursive)
6. [Developer Notes & Common C Pitfalls to Avoid](#6-developer-notes--common-c-pitfalls-to-avoid)
7. [Verification & Edge-Case Testing Matrix](#7-verification--edge-case-testing-matrix)

---

## 1. Recommended Incremental Build Order (7 Milestones)

Do **not** rewrite the entire program in one giant untested edit. Build and compile (`gcc -Wall -Wextra -std=c11 cricket.c -o cricket`) after each milestone below so bugs stay isolated:

| Milestone | Scope | Compile & Smoke-Test Goal |
| :---: | :--- | :--- |
| **M1** | **Struct Refactor (Batting Parity):** Define `typedef struct { ... } Player;` (include all 10 fields right away, zero-initializing bowling fields temporarily). Replace the 6 parallel arrays in `main()` and all function signatures with `Player team[MAX_PLAYER]`. | Program compiles cleanly and behaves identically to V5. |
| **M2** | **Bowling Stats & Economy Rate:** Add `calculate_economy_rate()`, cricket overs display (`balls / 6`, `balls % 6`), bowling prompts/validation in `add_player()`, updated `display_player_card()`, and **Option 3 (`show_bowling_metrics`)**. | Can add batsmen, bowlers, and all-rounders and view both Batting and Bowling tables. |
| **M3** | **Self-Documenting File Format & V5 Compatibility:** Update `save_data()` to write the 10-column header + 10 fields. Update `load_data()` to use `fgets()` + `sscanf()` supporting both 10-field (V6) and 6-field (V5) rows. | Old V5 `stats.txt` loads cleanly with `0` bowling stats, and saving writes the new 10-column header table. |
| **M4** | **Recursive Highest Score:** Implement `find_highest_runs_recursive(team, 0, player_count)` and **Option 7 (`show_highest_score`)**. | Empty DB prints a safe notice; populated DB prints highest runs and all tied players. |
| **M5** | **Expanded Top 5 Leaderboards:** Implement **Option 6 (`show_top_five_menu`)** with 5 modes (Batsmen: Avg, SR, Runs; Bowlers: Wickets, Economy) using a local filtered `Player pool[MAX_PLAYER]` copy and struct swap. | Economy sorts **lowest-first** and excludes `balls_bowled == 0`; `team[]` order stays unchanged. |
| **M6** | **Paginated Full Player Roster:** Implement **Option 4 (`show_paginated_roster`)** with `PAGE_SIZE = 10`, role badge (`BAT`/`BOWL`/`ALL`), and `[N]` / `[P]` / `[S]` (reusing `search_player`) / `[0]`. | 25+ players paginate cleanly 10 rows at a time without scrolling off screen. |
| **M7** | **Login, `djb2` Hash, Dynamic `stats_<userid>.txt` & Logout:** Add `auth_portal()`, `users.txt`, `snprintf(user_file, ..., "stats_%s.txt", user_id)`, `init_or_load_user_file()`, and **Option 9 (`Logout / Switch User`)**. | Two users (`alice`, `bob`) maintain isolated `stats_alice.txt` and `stats_bob.txt` files and can switch sessions via Logout. |

---

## 2. Core Data Structure Specification (`Player` Struct)

Replace the 6 parallel arrays with one unified `Player` blueprint supporting **pure batsmen**, **pure bowlers**, and **all-rounders**:

```c
#define MAX_PLAYER   100
#define NAME_LEN     50
#define USER_ID_LEN  32
#define PASS_LEN     64
#define FILE_PATH_LEN 64
#define PAGE_SIZE    10
#define USERS_FILE   "users.txt"

typedef struct
{
    int id;
    char name[NAME_LEN];

    /* Batting statistics */
    int innings;
    int runs;
    int times_out;
    int balls_faced;

    /* Bowling statistics */
    int bowling_innings;
    int wickets;
    int runs_conceded;
    int balls_bowled;
} Player;
```

### Derived Role Classification Rule
Do **not** store a redundant `role` string in the file (which could become inconsistent when stats are updated). Derive it dynamically whenever displaying a player:
- `p.innings > 0 && p.bowling_innings > 0` $\rightarrow$ `"ALL"` (All-Rounder)
- `p.innings > 0` $\rightarrow$ `"BAT"` (Batsman)
- `p.bowling_innings > 0` $\rightarrow$ `"BOWL"` (Bowler)
- Both `0` (e.g., squad member yet to play) $\rightarrow$ `"-"`

---

## 3. File Format Specifications (`users.txt` & `stats_<userid>.txt`)

### 3.1 Credentials File: `users.txt`
- **Format:** Pipe-delimited (`user_id|djb2_hash_ulong`), one account per line, no plain-text passwords:
  ```text
  reyad_07|210714636441
  mahmud_65|193491849
  coach_bd|6953516687550
  ```
- **Format specifier when writing:** `fprintf(fp, "%s|%lu\n", user_id, hash);`
- **Format specifier when reading:** `sscanf(line, "%31[^|]|%lu", stored_id, &stored_hash) == 2`

### 3.2 Dynamic Per-User Data File: `stats_<userid>.txt`
- **Naming Convention:** Built dynamically immediately after login/registration:
  ```c
  snprintf(user_file, sizeof(user_file), "stats_%s.txt", current_user_id);
  ```
- **Header Line (Line 1) + Pipe-Delimited Records (10 Columns):**
  ```text
  ID|Name|Innings|Runs|TimesOut|BallsFaced|BowlInn|Wickets|RunsConceded|BallsBowled
  101|Virat Kohli|5|248|4|200|1|0|14|12
  102|Shakib Al Hasan|6|215|4|178|6|11|142|132
  103|Jasprit Bumrah|2|12|0|15|6|14|108|144
  104|Babar Azam|6|310|5|265|0|0|0|0
  ```
- **Why Unpadded Pipe-Delimited + Header Line is Recommended:**
  1. Opening `stats_<userid>.txt` in Notepad/VS Code immediately tells the reader what all 10 numbers mean via Line 1.
  2. Unlike space-padded tables (`101 | Virat Kohli      | ...`), unpadded `|` fields will never accidentally append trailing spaces to `p.name` during `%49[^|]` parsing.
  3. Can be imported directly into Excel / LibreOffice / Pandas using `|` as the separator.

### 3.3 `.gitignore` Note
When you begin coding Version 6, consider adding `users.txt` and `stats_*.txt` alongside `stats.txt` in `.gitignore` so local test accounts and per-user data files don't clutter `git status`.

---

## 4. Mathematical Formulas, Sentinels & Cricket Notation Rules

All metric functions return `double` and use **`-1.0`** as the universal sentinel for undefined/non-applicable division by zero.

| Metric | Formula in C | Zero-Denominator Guard | Display when `< 0` |
| :--- | :--- | :--- | :--- |
| **Batting Average** | `(double)p.runs / p.times_out` | `if (p.times_out == 0) return -1.0;` | `"Undefined"` |
| **Batting Strike Rate** | `((double)p.runs / p.balls_faced) * 100.0` | `if (p.balls_faced == 0) return -1.0;` | `"N/A"` |
| **Bowling Economy Rate** | `(p.runs_conceded * 6.0) / p.balls_bowled` | `if (p.balls_bowled == 0) return -1.0;` | `"N/A"` |

### Why `balls_bowled` MUST Be Stored as an Integer (Not `float overs`)
In cricket notation, `4.3` overs means **4 overs and 3 balls = 27 balls** ($4.5$ mathematical overs), **not** $4.3$ mathematical overs!
- Suppose a bowler concedes `36` runs in `4.3` overs (`27` balls):
  - **Correct (`balls_bowled = 27`):** `(36 * 6.0) / 27 = 8.00` runs per over.
  - **Wrong (`float overs = 4.3`):** `36 / 4.3 = 8.37` runs per over (mathematically wrong!).
- To display overs in traditional cricket notation (`4.3`) from `balls_bowled`:
  ```c
  printf("%d.%d", p.balls_bowled / 6, p.balls_bowled % 6);
  ```

---

## 5. Subsystem Implementation Instructions & C Idioms

### 5.1 Safe Console Input Mixing (`scanf` + `fgets`)
Whenever `scanf("%d", &x)` reads an integer, it leaves the trailing `'\n'` inside `stdin`. If the next input call is `fgets()` (for reading `user_id`, `password`, or `player.name`), `fgets()` will immediately consume that leftover `'\n'` as an empty string unless you flush the buffer!
- **Rule:** Always call `clear_input_buffer()` right after every `scanf(...)`, **or** read lines with a unified helper:
  ```c
  int read_line_trimmed(char buf[], int size)
  {
      if (fgets(buf, size, stdin) == NULL)
      {
          buf[0] = '\0';
          return 0;
      }
      /* If input exceeded buffer size and had no '\n', flush remainder of line */
      if (strchr(buf, '\n') == NULL)
      {
          clear_input_buffer();
      }
      buf[strcspn(buf, "\r\n")] = '\0';
      return 1;
  }
  ```

### 5.2 Authentication, `user_id` Validation & `djb2` Password Hashing
1. **`user_id` Validation (`is_valid_user_id`):**
   - Must be `1` to `31` characters long.
   - Every character `c` must satisfy `isalnum((unsigned char)c) || c == '_' || c == '-'`.
   - **Why:** `user_id` is interpolated directly into `"stats_%s.txt"`. Whitelisting `[A-Za-z0-9_-]` simultaneously prevents path traversal (`../`), invalid Windows filename characters (`\ / : * ? " < > |`), spaces, and `|` delimiter injection in `users.txt`.
2. **Password Validation:**
   - Must be non-empty (`strlen(pass) >= 1`) and must not contain `'\r'` or `'\n'` (already stripped by `read_line_trimmed`). Because only the numeric hash is written to `users.txt`, special characters in passwords are completely safe!
3. **`djb2` Deterministic Hash Function:**
   ```c
   unsigned long hash_password_djb2(const char *str)
   {
       unsigned long hash = 5381UL;
       int c;
       while ((c = (unsigned char)*str++) != 0)
       {
           hash = ((hash << 5) + hash) + (unsigned long)c; /* hash * 33 + c */
       }
       /* Keep within 64-bit / 32-bit portable decimal range if desired, or mask to 64-bit */
       return hash & 0xFFFFFFFFUL;
   }
   ```
   > **Portability Tip:** Masking with `& 0xFFFFFFFFUL` guarantees that `unsigned long` produces the **exact same decimal hash** on both Windows (`unsigned long` is 32-bit even on 64-bit Windows!) and Linux/macOS (`unsigned long` is 64-bit)! That way, if `users.txt` is copied from a Windows PC to a Linux lab machine ("different device"), login hashes still match 100%!

### 5.3 Dynamic Per-User File Auto-Creation & V5 Backward-Compatible Loader
1. **When `init_or_load_user_file(user_file, team, &player_count)` runs after Login or Registration:**
   - Try `FILE *fp = fopen(user_file, "r");`.
   - **If `fp == NULL`** (brand-new registration, `users.txt` copied to a new device without stats files, or file deleted):
     - Open `fopen(user_file, "w")`, write the 10-column header line, `fclose()`, set `*player_count = 0`, and inform the user: `"Initialized new data file 'stats_<userid>.txt'."`
   - **If `fp != NULL`**: close `fp` (or read directly) using `load_data()`:
2. **`load_data()` Parsing Logic (`fgets` + `sscanf`):**
   ```c
   char line[256];
   int count = 0;

   while (count < MAX_PLAYER && fgets(line, sizeof(line), fp) != NULL)
   {
       /* Skip header line, separator lines, or blank lines */
       if (!isdigit((unsigned char)line[0]))
       {
           continue;
       }

       Player p = {0};
       int fields = sscanf(line, "%d|%49[^|]|%d|%d|%d|%d|%d|%d|%d|%d",
                           &p.id, p.name,
                           &p.innings, &p.runs, &p.times_out, &p.balls_faced,
                           &p.bowling_innings, &p.wickets, &p.runs_conceded, &p.balls_bowled);

       if (fields == 10 || fields == 6)
       {
           /* If fields == 6 (legacy V5 row), p's 4 bowling fields are already 0 from {0}! */
           team[count++] = p;
       }
   }
   ```

### 5.4 Expanded Top 5 Leaderboards (Non-Destructive `pool[]` Filter + Asc/Desc Sort)
Use a single unified ranking engine controlled by `mode` (`1` to `5`):

| Mode | Category | Leaderboard Title | Eligibility Filter (`is_eligible`) | Metric Extractor | Sort Order |
| :---: | :--- | :--- | :--- | :--- | :--- |
| **`1`** | Batsmen | Top 5 by Batting Average | `p.times_out > 0` | `calculate_average(p)` | **Descending** (`v1 < v2` swaps) |
| **`2`** | Batsmen | Top 5 by Strike Rate | `p.balls_faced > 0` | `calculate_strike_rate(p)` | **Descending** (`v1 < v2` swaps) |
| **`3`** | Batsmen | Top 5 by Total Runs | `p.innings > 0` | `(double)p.runs` | **Descending** (`v1 < v2` swaps) |
| **`4`** | Bowlers | Top 5 by Wickets Taken | `p.bowling_innings > 0` | `(double)p.wickets` | **Descending** (`v1 < v2` swaps) |
| **`5`** | Bowlers | Top 5 by Economy Rate | `p.balls_bowled > 0` | `calculate_economy_rate(p)` | **Ascending** (`v1 > v2` swaps) |

- **Tie-breaker tip (optional polish):** When two bowlers have the same wicket count (`Mode 4`), breaking ties by **lower `runs_conceded` / lower economy** looks great; when two batsmen have the same runs (`Mode 3`), breaking ties by **higher strike rate** is a nice touch.
- **Why copy into `Player pool[MAX_PLAYER]`?**
  1. Excludes ineligible players cleanly before sorting (so `pool_count` reflects actual ranked candidates).
  2. Preserves the user's original insertion/ID order in `team[]` instead of permanently scrambling `team[]` every time someone views a leaderboard.

### 5.5 Paginated Full Player Roster with Inline Search
- Keep the table width $\le 76$ columns so standard 80-column terminals never wrap lines:
  ```text
  ============================================================================
   ID   Name               Role   Runs     Avg   Wkts    Overs    Econ
  ----------------------------------------------------------------------------
   101  Virat Kohli        ALL     248   62.00      0      2.0    7.00
   102  Shakib Al Hasan    ALL     215   53.75     11     22.0    6.45
   103  Jasprit Bumrah     ALL      12  Undef.     14     24.0    4.50
   104  Babar Azam         BAT     310   62.00      0      0.0     N/A
  ----------------------------------------------------------------------------
   Showing 1-4 of 4 (Page 1/1) | [N] Next  [P] Prev  [S] Search  [0] Back:
  ============================================================================
  ```
- Format `Avg` and `Econ` into tiny `char avg_str[12], econ_str[12], overs_str[12]` buffers with `snprintf()` first, then print the entire row in one clean `printf("%-4d  %-18.18s %-4s  %5d  %7s  %5d  %7s  %7s\n", ...)`.

### 5.6 Recursive Highest Score (`find_highest_runs_recursive`)
- **Signature:**
  ```c
  int find_highest_runs_recursive(const Player team[], int index, int count)
  {
      if (index == count - 1)
      {
          return team[index].runs;
      }

      int rest_max = find_highest_runs_recursive(team, index + 1, count);
      return (team[index].runs > rest_max) ? team[index].runs : rest_max;
  }
  ```
- **Stack Safety Note:** Because `MAX_PLAYER` is `100`, the maximum recursion depth is at most `100` stack frames (~3–4 KB of stack), which is completely safe on every OS. Always guard `if (player_count == 0)` in the caller (`show_highest_score`) **before** calling `find_highest_runs_recursive(team, 0, player_count)`!

---

## 6. Developer Notes & Common C Pitfalls to Avoid

1. **Forgetting to Reset `player_count = 0` on Logout / User Switch:**
   - If User A logs in with 15 players and chooses **Option 9 (Logout)**, and User B logs in with an empty file, failing to set `player_count = 0` before loading User B's file could leave User A's players in RAM! Always reset `player_count = 0` and clear `user_id` / `user_file` on logout and at the start of `load_data()`.
2. **Allowing `|` Inside `player.name`:**
   - Since `stats_<userid>.txt` uses `|` as its column delimiter, entering `"Virat|Kohli"` would shift all subsequent columns during `sscanf`! Reject names containing `'|'` during `add_player()` validation (`strchr(p.name, '|') != NULL`).
3. **Allowing `balls_bowled > 0` or `wickets > 0` When `bowling_innings == 0`:**
   - If a user enters `bowling_innings = 0` (meaning the player never bowled), enforce `wickets == 0`, `runs_conceded == 0`, and `balls_bowled == 0` (or even better: in `add_player()`, if the user enters `bowling_innings == 0`, automatically set `wickets = 0`, `runs_conceded = 0`, `balls_bowled = 0` without making them type `0` three more times! Do the exact same shortcut when `innings == 0` for pure bowlers!).
   > **UX Tip:** Auto-zeroing remaining batting prompts when `innings == 0` (and auto-zeroing remaining bowling prompts when `bowling_innings == 0`) makes entering pure bowlers and pure batsmen twice as fast!
4. **32-bit vs. 64-bit `unsigned long` Hash Mismatch Across Devices:**
   - On Windows (MSVC/MinGW x64), `sizeof(unsigned long) == 4`, whereas on 64-bit Linux/macOS `sizeof(unsigned long) == 8`. Always mask `djb2` with `& 0xFFFFFFFFUL` (or use `uint32_t` from `<stdint.h>` with `PRIu32`) so `users.txt` works identically across devices and OSes.

---

## 7. Verification & Edge-Case Testing Matrix

Use this checklist to verify your Version 6 implementation before submission:

| # | Test Case | Action / Input | Expected Behavior |
| :-: | :--- | :--- | :--- |
| **1** | **New User Registration** | Register `user_01` with password `secret` | `users.txt` gets `user_01|<hash>`; `stats_user_01.txt` is auto-created with the 10-column header line; session starts with `0` players. |
| **2** | **Duplicate / Unsafe User ID** | Register `user_01` again, or `bad/../id`, or `a|b` | Rejected with clear validation message; no file created. |
| **3** | **Missing Stats File on Login** | Delete `stats_user_01.txt` manually, then log in as `user_01` | Login succeeds via `users.txt`; missing `stats_user_01.txt` is automatically re-created with header line; `player_count = 0`. |
| **4** | **Multi-User Isolation & Logout** | Add 2 players as `user_01`, choose **Logout**, register/login as `user_02` | `stats_user_01.txt` saved with 2 players; `user_02` sees `0` players; `stats_user_02.txt` is completely separate. |
| **5** | **Undefeated Batsman (`times_out == 0`)** | Add player with `innings = 3, runs = 120, times_out = 0, balls = 95` | Batting Average prints `Undefined` (no crash); player is excluded from Top 5 Batting Average but included in Top 5 Strike Rate & Total Runs. |
| **6** | **Pure Batsman in Bowling Economy** | Add batsman with `bowling_innings = 0, balls_bowled = 0` | Economy prints `N/A`; player does **not** appear in Top 5 Bowlers by Economy Rate or Wickets. |
| **7** | **Cricket Overs & Economy Math** | Add bowler with `runs_conceded = 36, balls_bowled = 27` | Overs displays `4.3` (`27/6 = 4`, `27%6 = 3`) and Economy displays `8.00` (`(36 * 6.0) / 27`). |
| **8** | **Economy Ascending Sort Order** | Bowler A (`5.20`), Bowler B (`3.75`), Bowler C (`7.10`) | Top 5 Economy ranks: `#1 Bowler B (3.75)`, `#2 Bowler A (5.20)`, `#3 Bowler C (7.10)`. |
| **9** | **Paginated Roster Navigation** | Load 15 players -> Option 4 -> press `N`, `P`, `S`, `0` | Page 1 shows 1–10; `N` shows 11–15 (Page 2/2); `P` returns to 1–10; `S` searches & displays player card then returns to roster; `0` exits to menu. |
| **10** | **Recursive Max on Empty & Tied DB** | Run Option 7 on `0` players, then with two players tied at `310` runs | Empty DB safely prints `"No player records"`; tied DB returns `310` via recursion and lists both players. |
| **11** | **V5 File Backward Compatibility** | Paste a 6-field V5 row (`105|Liton Das|4|160|3|130`) into `stats_user_01.txt` and load | Loads batting fields accurately and initializes all 4 bowling fields to `0`. |
| **12** | **Input Buffer Resilience** | Enter letters `"abc"` at numeric menu/stat prompts | `clear_input_buffer()` flushes bad input cleanly without infinite loops. |
