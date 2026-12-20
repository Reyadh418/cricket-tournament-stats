# Cricket Tournament Statistics Tracker — Version 6 Diagrams & Program Flowcharts

> **Version 6 (V6) — Goal:** Unified `Player` Struct Refactor, Recursion, Bowler Statistics & Economy Rate, Expanded Top 5 Leaderboards, Paginated Full Roster, Self-Documenting File Headers (with V5 Compatibility), and Multi-User Login (`users.txt` + `stats_<userid>.txt`)

This document provides the complete set of **ISO 5807 / ANSI standard program flowcharts** (rendered as high-resolution PNG images in this folder) and **system architecture & memory diagrams** (Mermaid) for Version 6 of the Cricket Tournament Statistics Tracker.

For step-by-step coding instructions, data schemas, edge-case rules, and implementation notes, see **[INSTRUCTIONS_AND_NOTES.md](./INSTRUCTIONS_AND_NOTES.md)**.

---

## Table of Contents

- [ANSI / ISO 5807 Flowchart Symbol Key](#ansi--iso-5807-flowchart-symbol-key)
- [Part 1: Program Flowcharts (Images)](#part-1-program-flowcharts-images)
  - [1. Authentication, Dynamic User File & Main Menu Dispatch](#1-authentication-dynamic-user-file--main-menu-dispatch)
  - [2. Add Player Batting & Bowling Performance (Option 1)](#2-add-player-batting--bowling-performance-option-1)
  - [3. Batting & Bowling Metrics Calculation (Options 2 & 3)](#3-batting--bowling-metrics-calculation-options-2--3)
  - [4. Paginated Full Player Roster & Inline Search (Options 4 & 5)](#4-paginated-full-player-roster--inline-search-options-4--5)
  - [5. Expanded Top 5 Batsmen & Bowlers Leaderboards (Option 6)](#5-expanded-top-5-batsmen--bowlers-leaderboards-option-6)
  - [6. Recursive Highest Score Algorithm (Option 7)](#6-recursive-highest-score-algorithm-option-7)
  - [7. Dynamic Per-User File I/O & V5 Backward Compatibility (Option 8)](#7-dynamic-per-user-file-io--v5-backward-compatibility-option-8)
- [Part 2: Architecture, Memory & Lifecycle Diagrams](#part-2-architecture-memory--lifecycle-diagrams)
  - [8. Modular Function Hierarchy / Structure Chart](#8-modular-function-hierarchy--structure-chart)
  - [9. Memory Layout Refactor: V5 Parallel Arrays vs. V6 Unified `Player` Struct](#9-memory-layout-refactor-v5-parallel-arrays-vs-v6-unified-player-struct)
  - [10. Authentication, `djb2` Hashing & Dynamic Per-User File Lifecycle](#10-authentication-djb2-hashing--dynamic-per-user-file-lifecycle)
  - [11. Recursive Call Stack Push & Unwind (`find_highest_runs_recursive`)](#11-recursive-call-stack-push--unwind-find_highest_runs_recursive)
  - [12. Paginated Roster & Output Parameter Pointer Data-Flow (`*found_index`)](#12-paginated-roster--output-parameter-pointer-data-flow-found_index)
  - [13. Version 6 Application State Machine](#13-version-6-application-state-machine)
- [Part 3: Version 6 Function Prototype & Contract Summary](#part-3-version-6-function-prototype--contract-summary)

---

## ANSI / ISO 5807 Flowchart Symbol Key

| Symbol | Color in Images | Meaning |
| :--- | :--- | :--- |
| **Rounded Stadium (Oval)** | Green (`START`) / Red (`END`, `RETURN`) | Program or function entry and termination point |
| **Rectangle** | Blue | Internal processing, struct assignment, variable initialization, loop counters |
| **Double-Sided Rectangle** | Purple | Predefined process / function call (subroutine invocation) |
| **Parallelogram** | Amber | Console or file Input / Output (`printf`, `fgets`, `scanf`, `fprintf`) |
| **Diamond** | Orange | Boolean decision / multi-way branching (`if`, `while`, `for`, `switch`) |
| **Circle** | Gray | Flow merge / loop re-entry connector |

---

## Part 1: Program Flowcharts (Images)

### 1. Authentication, Dynamic User File & Main Menu Dispatch

Version 6 introduces a **two-phase session loop** inside `main()`:
1. **Phase 1 — Authentication & Per-User File Setup:** Prompts the user to **Login (`1`)**, **Register (`2`)**, or **Exit (`0`)**. Credentials are stored in `users.txt` as `user_id|password_hash` using the `djb2` `unsigned long` hash algorithm. Upon successful login or registration, the program resets `player_count = 0`, builds the user-specific filename `stats_<userid>.txt` via `snprintf()`, and calls `init_or_load_user_file()` (which automatically creates the file with its 10-column header line if missing, or loads existing records).
2. **Phase 2 — Main Menu Dispatch:** Runs the authenticated `do-while` menu loop across Options `1–9` and `0`. Selecting **Option `9` (Logout / Switch User)** saves the active user's records to `stats_<userid>.txt` and loops directly back to the Phase 1 Auth Portal without terminating the process. Selecting **Option `0` (Save & Exit)** auto-saves and exits cleanly.

![Authentication, Dynamic User File & Main Menu Dispatch Flowchart](./01_main_and_auth_flowchart.png)

---

### 2. Add Player Batting & Bowling Performance (Option 1)

Populates a single local `Player p` struct instance in two validated stages before assigning `team[*count] = p`:
- **Phase 1 (Capacity, Unique ID & Batting Validation):** Checks `*count >= MAX_PLAYERS`, ensures `p.id > 0` and unique via `find_player(p.id, team, *count, &idx)`, reads `p.name` (disallowing empty names and the `|` delimiter), and validates batting constraints (`innings >= 0`, `runs >= 0`, `0 <= times_out <= innings`, `balls_faced >= 0`).
- **Phase 2 (Bowling Validation & Struct Assignment):** Reads and validates `p.bowling_innings >= 0`, `p.wickets >= 0`, `p.runs_conceded >= 0`, `p.balls_bowled >= 0`, and logical consistency (`bowling_innings > 0` whenever `balls_bowled > 0` or `wickets > 0`). Stores the unified `Player` struct into `team[*count]` in one assignment, increments `*count`, and displays the complete batting + bowling summary card.

![Add Player Batting & Bowling Performance Flowchart](./02_add_performance_flowchart.png)

---

### 3. Batting & Bowling Metrics Calculation (Options 2 & 3)

All three derived metrics accept a `Player` struct (or `const Player *`), cast integer operands to floating-point (`double`) to avoid integer-division truncation, and return the sentinel `-1.0` when the denominator is `0`:

![Batting & Bowling Metrics Calculation Flowchart](./03_metrics_and_economy_flowchart.png)

- **Batting Average (`calculate_average`):**
  - `p.times_out == 0` $\rightarrow$ `-1.0` (displayed as `Undefined` for undefeated batsmen)
  - Otherwise $\rightarrow$ `(double)p.runs / p.times_out`
- **Batting Strike Rate (`calculate_strike_rate`):**
  - `p.balls_faced == 0` $\rightarrow$ `-1.0` (displayed as `N/A`)
  - Otherwise $\rightarrow$ `((double)p.runs / p.balls_faced) * 100.0`
- **Bowling Economy Rate (`calculate_economy_rate`):**
  - Stored internally using integer `balls_bowled` (preventing decimal-over bugs where `4.3` overs means `27` balls, not `4.3 * 6 = 25.8` balls).
  - `p.balls_bowled == 0` $\rightarrow$ `-1.0` (displayed as `N/A`)
  - Otherwise $\rightarrow$ `(p.runs_conceded * 6.0) / p.balls_bowled`
  - **Cricket Overs Display:** Formatted as `%d.%d` using `p.balls_bowled / 6` (completed overs) and `p.balls_bowled % 6` (remaining legal deliveries).

---

### 4. Paginated Full Player Roster & Inline Search (Options 4 & 5)

Prevents terminal flooding on large databases (up to `100` players) while integrating direct search access:
- **Phase 1 (`show_paginated_roster`):** Slices `team[]` into pages of `PAGE_SIZE = 10` (`start = page * 10`, `end = min(start + 10, count)`). Derives each player's role badge (`ALL` if both `innings > 0` and `bowling_innings > 0`, `BAT` if `innings > 0`, `BOWL` if `bowling_innings > 0`, `-` otherwise) and prints a compact 1-line row using fixed width and string precision (`%-18.18s`) so long names never wrap. Supports `[N]` Next, `[P]` Previous, `[S]` Inline Search (reusing `search_player()`), and `[0]` Back.
- **Phase 2 (`search_player` & `*found_index`):** Preserves the C **output parameter** contract via pointer pass-by-reference (`find_player(id, team, count, &found_index)` and case-insensitive `find_player_by_name(query, team, count, &found_index)`).

![Paginated Full Player Roster & Inline Search Flowchart](./04_paginated_list_and_search_flowchart.png)

---

### 5. Expanded Top 5 Batsmen & Bowlers Leaderboards (Option 6)

Supports **5 distinct leaderboard modes** across batting and bowling without corrupting the main `team[]` order or allowing non-participating players into rate rankings:
1. **Eligibility Filtering into Local Copy (`Player pool[MAX_PLAYERS]`):**
   - Mode `1` (Batsmen — Batting Average, **Descending**): requires `times_out > 0`
   - Mode `2` (Batsmen — Strike Rate, **Descending**): requires `balls_faced > 0`
   - Mode `3` (Batsmen — Total Runs, **Descending**): requires `innings > 0`
   - Mode `4` (Bowlers — Wickets Taken, **Descending**): requires `bowling_innings > 0`
   - Mode `5` (Bowlers — Economy Rate, **Ascending — Lowest First**): requires `balls_bowled > 0` (critical so pure batsmen with `0` balls bowled do not appear at `#1` with `0.00` economy)
2. **Direction-Aware Struct Bubble Sort:** Sorts `pool[0 .. pool_count - 1]` using a single-statement C struct swap (`Player tmp = pool[j]; pool[j] = pool[j+1]; pool[j+1] = tmp;`), replacing Version 5's error-prone 6-array simultaneous swap.

![Expanded Top 5 Batsmen & Bowlers Leaderboards Flowchart](./05_top_five_leaderboards_flowchart.png)

---

### 6. Recursive Highest Score Algorithm (Option 7)

Fulfils the Version 6 algorithmic recursion requirement over `Player team[]`:
- **Caller Guard (`show_highest_score`):** Checks `count == 0` before invoking recursion (since an empty array has no valid `count - 1` index), calls `max_runs = find_highest_runs_recursive(team, 0, count)`, and lists all players tied at `max_runs`.
- **Recursive Function (`find_highest_runs_recursive`):**
  - **Base Case:** When `index == count - 1`, returns `team[index].runs`.
  - **Recursive Step:** Computes `rest_max = find_highest_runs_recursive(team, index + 1, count)` and returns `(team[index].runs > rest_max) ? team[index].runs : rest_max`.

![Recursive Highest Score Algorithm Flowchart](./06_recursive_highest_score_flowchart.png)

---

### 7. Dynamic Per-User File I/O & V5 Backward Compatibility (Option 8)

Upgrades persistence from a single hardcoded headerless `stats.txt` to human-readable, self-documenting per-user files (`stats_<userid>.txt`):
- **`save_data(user_file, team, count)`:** Writes the 10-column pipe-delimited header line (`ID|Name|Innings|Runs|TimesOut|BallsFaced|BowlInn|Wickets|RunsConceded|BallsBowled`) followed by one 10-field line per `Player` struct.
- **`init_or_load_user_file(user_file, team, &count)`:**
  - If `fopen(user_file, "r")` returns `NULL` (new user registration, login on a new device where only `users.txt` exists, or deleted data file), automatically creates `stats_<userid>.txt` with the header line and initializes `*count = 0`.
  - Reads line-by-line via `fgets()`, skips header/blank lines (`!isdigit((unsigned char)line[0])`), and parses fields via `sscanf()`:
    - `n == 10`: Loads full V6 record (batting + bowling).
    - `n == 6`: **V5 Backward Compatibility** — loads the 6 batting fields and zero-initializes the 4 bowling fields (`0`).

![Dynamic Per-User File I/O & V5 Compatibility Flowchart](./07_dynamic_file_io_flowchart.png)

---

## Part 2: Architecture, Memory & Lifecycle Diagrams

### 8. Modular Function Hierarchy / Structure Chart

Shows the top-down modular decomposition of Version 6 across its eight subsystems: **Authentication**, **Player Entry**, **Metrics**, **Roster Pagination**, **Search**, **Multi-Mode Leaderboards**, **Recursion**, and **Dynamic File I/O**.

```mermaid
flowchart TD
    MAIN["main()"]

    MAIN --> BANNER["print_banner()"]
    MAIN --> AUTH["auth_portal()"]
    MAIN --> INIT_F["init_or_load_user_file()"]
    MAIN --> MENU["print_menu(user_id)"]

    AUTH --> LOGIN["login_user()"]
    AUTH --> REG["register_user()"]
    LOGIN --> HASH["hash_password_djb2()"]
    REG --> HASH
    REG --> VALID_ID["is_valid_user_id()"]
    REG --> DUP_U["user_exists()"]

    MAIN --> OPT1["1: add_player()"]
    MAIN --> OPT2["2: show_batting_metrics()"]
    MAIN --> OPT3["3: show_bowling_metrics()"]
    MAIN --> OPT4["4: show_paginated_roster()"]
    MAIN --> OPT5["5: search_player()"]
    MAIN --> OPT6["6: show_top_five_menu()"]
    MAIN --> OPT7["7: show_highest_score()"]
    MAIN --> OPT8["8: save_load_menu()"]
    MAIN --> OPT9["9: Logout -> save_data() & Auth"]
    MAIN --> OPT0["0: Exit -> save_data()"]

    OPT1 --> FIND_ID["find_player(..., &idx)"]
    OPT1 --> CARD["display_player_card()"]

    OPT2 --> AVG["calculate_average(Player)"]
    OPT2 --> SR["calculate_strike_rate(Player)"]

    OPT3 --> ECON["calculate_economy_rate(Player)"]

    OPT4 --> ROLE["get_player_role()"]
    OPT4 --> OPT5

    OPT5 --> FIND_ID
    OPT5 --> FIND_NAME["find_player_by_name(..., &idx)"]
    OPT5 --> CARD

    CARD --> AVG
    CARD --> SR
    CARD --> ECON

    OPT6 --> ELIG["is_eligible_for_mode()"]
    OPT6 --> MVAL["get_metric_for_mode()"]
    OPT6 --> SORT["sort_player_pool()"]
    MVAL --> AVG
    MVAL --> SR
    MVAL --> ECON

    OPT7 --> REC["find_highest_runs_recursive(team, 0, count)"]

    OPT8 --> SAVE["save_data(user_file, team, count)"]
    OPT8 --> LOAD["load_data(user_file, team, &count)"]
    INIT_F --> LOAD
```

---

### 9. Memory Layout Refactor: V5 Parallel Arrays vs. V6 Unified `Player` Struct

In Version 5, a single player's attributes were scattered across **6 separate arrays** in memory, requiring 6 array parameters on every function signature and 6 manual swaps during Bubble Sort. In Version 6, every player is a **contiguous `Player` struct (`88` bytes typical on 64-bit / 32-bit `int` platforms)** inside a single array `Player team[MAX_PLAYERS]`.

| Field Offset | Member Name | C Type | Category | Purpose / Constraint |
| :---: | :--- | :--- | :--- | :--- |
| `0` | `id` | `int` (`4 B`) | Identity | Unique positive integer (`> 0`) |
| `4` | `name` | `char[50]` (`50 B` + `2 B` pad) | Identity | Full name (`'\0'`-terminated, no `\|`) |
| `56` | `innings` | `int` (`4 B`) | Batting | Batting innings (`>= 0`) |
| `60` | `runs` | `int` (`4 B`) | Batting | Total runs scored (`>= 0`) |
| `64` | `times_out` | `int` (`4 B`) | Batting | Dismissals (`0 <= times_out <= innings`) |
| `68` | `balls_faced` | `int` (`4 B`) | Batting | Legal balls faced (`>= 0`) |
| `72` | `bowling_innings` | `int` (`4 B`) | Bowling | Innings bowled (`>= 0`) |
| `76` | `wickets` | `int` (`4 B`) | Bowling | Total wickets taken (`>= 0`) |
| `80` | `runs_conceded` | `int` (`4 B`) | Bowling | Total runs given (`>= 0`) |
| `84` | `balls_bowled` | `int` (`4 B`) | Bowling | Total legal deliveries bowled (`>= 0`) |

```mermaid
flowchart LR
    subgraph V5["Version 5: 6 Disjoint Parallel Arrays"]
        V5_ID["ids[100]"]
        V5_NM["names[100][50]"]
        V5_IN["innings[100]"]
        V5_RN["runs[100]"]
        V5_TO["times_out[100]"]
        V5_BF["balls_faced[100]"]
    end

    subgraph V6["Version 6: Single Contiguous Array — Player team[100]"]
        P0["team[0]: Player<br/>{id, name, batting[4], bowling[4]}"]
        P1["team[1]: Player<br/>{id, name, batting[4], bowling[4]}"]
        PN["team[count - 1]: Player<br/>{id, name, batting[4], bowling[4]}"]
        P0 --- P1 --- PN
    end

    V5 -- "Struct Refactor +<br/>Bowling Expansion" --> V6

    SWAP["Single-Statement Struct Swap:<br/>Player tmp = pool[j]<br/>pool[j] = pool[j + 1]<br/>pool[j + 1] = tmp"]
    V6 --> SWAP
```

---

### 10. Authentication, `djb2` Hashing & Dynamic Per-User File Lifecycle

Traces how multiple users on the same device remain isolated via `users.txt` and `stats_<userid>.txt`, how missing user files are auto-initialized with a header, and how **Logout / Switch User** transitions cleanly without data leakage.

```mermaid
sequenceDiagram
    actor User
    participant Main as main() & Auth Portal
    participant UsersDB as users.txt (Credentials)
    participant UserStats as stats_(userid).txt (Per-User Data)

    User->>Main: Launch ./cricket
    Main->>User: Show Auth Menu [1. Login | 2. Register | 0. Exit]

    alt New User Selects 2 (Register)
        User->>Main: Enter user_id ("reyad_07") & password
        Main->>Main: Validate user_id chars [A-Za-z0-9_-]
        Main->>UsersDB: Scan users.txt for duplicate "reyad_07"
        Main->>Main: hash = hash_password_djb2(password)
        Main->>UsersDB: Append "reyad_07|hash" line
    else Existing User Selects 1 (Login)
        User->>Main: Enter user_id ("reyad_07") & password
        Main->>Main: hash = hash_password_djb2(password)
        Main->>UsersDB: Match "reyad_07" and compare stored hash
    end

    Main->>Main: player_count = 0, snprintf(user_file, sizeof(user_file), "stats_%s.txt", user_id)
    Main->>UserStats: fopen("stats_reyad_07.txt", "r")
    alt File Missing (New User / New Device / Deleted File)
        Main->>UserStats: fopen("w") -> Write 10-column Header -> fclose()
        Note over Main: Start session with player_count = 0
    else File Exists
        UserStats-->>Main: fgets() + sscanf() (skip header, load V6 10-col or V5 6-col)
    end

    loop Authenticated Menu Loop
        User->>Main: Options 1-8 (Add, Metrics, Paginated List, Top 5, Recursion, Save/Load)
    end

    alt Option 9 (Logout / Switch User)
        Main->>UserStats: save_data("stats_reyad_07.txt", team, player_count)
        Main->>Main: Reset player_count = 0, clear user_id
        Main->>User: Return to Auth Menu (User B can now log in -> "stats_mahmud.txt")
    else Option 0 (Save & Exit)
        Main->>UserStats: save_data("stats_reyad_07.txt", team, player_count)
        Main-->>User: Print Goodbye & Terminate (return 0)
    end
```

---

### 11. Recursive Call Stack Push & Unwind (`find_highest_runs_recursive`)

Visualizes the recursive call stack for an example 4-player array `team[]` with runs `[145, 310, 88, 248]` (`count = 4`):

| Stack Frame Depth | Call Arguments | Base Case (`index == 3`)? | `team[index].runs` | Returned `rest_max` | Frame Return Value |
| :---: | :--- | :---: | :---: | :---: | :---: |
| **Frame 1 (Top Caller)** | `(team, 0, 4)` | No (`0 != 3`) | `145` | `310` | `max(145, 310)` $\rightarrow$ **`310`** |
| **Frame 2** | `(team, 1, 4)` | No (`1 != 3`) | `310` | `248` | `max(310, 248)` $\rightarrow$ **`310`** |
| **Frame 3** | `(team, 2, 4)` | No (`2 != 3`) | `88` | `248` | `max(88, 248)` $\rightarrow$ **`248`** |
| **Frame 4 (Base Case)** | `(team, 3, 4)` | **Yes (`3 == 3`)** | `248` | *(no call)* | **`248`** |

```mermaid
sequenceDiagram
    participant Caller as show_highest_score()
    participant F0 as Frame 0: index=0 (runs=145)
    participant F1 as Frame 1: index=1 (runs=310)
    participant F2 as Frame 2: index=2 (runs=88)
    participant F3 as Frame 3: index=3 (runs=248)

    Caller->>F0: find_highest_runs_recursive(team, 0, 4)
    F0->>F1: find_highest_runs_recursive(team, 1, 4)
    F1->>F2: find_highest_runs_recursive(team, 2, 4)
    F2->>F3: find_highest_runs_recursive(team, 3, 4)
    Note over F3: Base Case: index == count - 1 (3 == 3)
    F3-->>F2: return 248
    Note over F2: max(88, 248) = 248
    F2-->>F1: return 248
    Note over F1: max(310, 248) = 310
    F1-->>F0: return 310
    Note over F0: max(145, 310) = 310
    F0-->>Caller: return 310
```

---

### 12. Paginated Roster & Output Parameter Pointer Data-Flow (`*found_index`)

Shows how the Paginated Roster (`Option 4`) renders 10-player slices without flooding the console and delegates `[S]` directly to `search_player()`, which uses the `*found_index` output parameter pointer pattern.

```mermaid
sequenceDiagram
    actor User
    participant Roster as show_paginated_roster()
    participant Search as search_player()
    participant Finder as find_player(..., int *found_index)

    User->>Roster: Select Option 4 (Full Player Roster)
    loop Pagination Loop (cmd != '0')
        Roster->>User: Render team[page*10 .. min(page*10+10, count)-1] (1 line/player)
        Roster->>User: Prompt [N] Next | [P] Prev | [S] Search | [0] Back
        alt User enters 'N' or 'P'
            User->>Roster: 'N' / 'P'
            Roster->>Roster: Adjust page within [0 .. total_pages - 1]
        else User enters 'S' (Inline Search)
            User->>Roster: 'S'
            Roster->>Search: Call search_player(team, count)
            User->>Search: Choose ID search & enter ID (e.g., 102)
            Search->>Finder: find_player(102, team, count, &found_index)
            Note over Finder: *found_index = -1 -> scan team[i].id -> *found_index = i
            Finder-->>Search: return (void)
            Search->>User: Display full batting + bowling card for team[found_index]
            Search-->>Roster: return to current roster page
        end
    end
    User->>Roster: '0' (Back to Main Menu)
```

---

### 13. Version 6 Application State Machine

Models the complete multi-user session lifecycle, including registration, login retry, automatic per-user file initialization, paginated browsing, non-destructive leaderboard sorting, logout/user-switching, and auto-save termination.

```mermaid
stateDiagram-v2
    [*] --> Startup
    Startup --> AuthPortal : print_banner()

    state AuthPortal {
        [*] --> AwaitingAuthChoice
        AwaitingAuthChoice --> VerifyingLogin : Choice 1 (Login)
        AwaitingAuthChoice --> RegisteringUser : Choice 2 (Register)
        VerifyingLogin --> AwaitingAuthChoice : Invalid ID or hash mismatch
        RegisteringUser --> AwaitingAuthChoice : Invalid ID chars or duplicate ID
    }

    AuthPortal --> [*] : Choice 0 (Exit Program)
    VerifyingLogin --> InitUserFile : Credentials verified
    RegisteringUser --> InitUserFile : Appended to users.txt

    InitUserFile --> EmptyRoster : stats_(userid).txt missing (Auto-created with header)
    InitUserFile --> PopulatedRoster : Loaded N > 0 records (V6 10-col or V5 6-col)

    state AuthenticatedSession {
        EmptyRoster --> PopulatedRoster : Option 1 (Add valid Player struct)
        EmptyRoster --> EmptyRoster : Options 2-7 (Show "No records")
        EmptyRoster --> PopulatedRoster : Option 8 (Load non-empty file)

        PopulatedRoster --> PopulatedRoster : Option 1 (Add Player if count < MAX_PLAYERS)
        PopulatedRoster --> PopulatedRoster : Option 2 (Batting Avg & Strike Rate)
        PopulatedRoster --> PopulatedRoster : Option 3 (Bowling Wickets & Economy)
        PopulatedRoster --> PaginatedView : Option 4 (Roster Page 1..P)
        PaginatedView --> PaginatedView : [N] Next / [P] Prev / [S] Inline Search
        PaginatedView --> PopulatedRoster : [0] Back to Main Menu
        PopulatedRoster --> PopulatedRoster : Option 5 (Search via *found_index)
        PopulatedRoster --> PopulatedRoster : Option 6 (Top 5 on filtered pool[] copy)
        PopulatedRoster --> PopulatedRoster : Option 7 (Recursive Highest Runs)
        PopulatedRoster --> PopulatedRoster : Option 8 (Manual Save / Reload)
    }

    AuthenticatedSession --> LogoutSave : Option 9 (Logout / Switch User)
    LogoutSave --> AuthPortal : save_data(user_file) & player_count = 0

    AuthenticatedSession --> AutoSaveExit : Option 0 (Save & Exit)
    AutoSaveExit --> [*] : save_data(user_file) & return 0
```

---

## Part 3: Version 6 Function Prototype & Contract Summary

| Subsystem | Function Prototype | Role & Key Version 6 Concept |
| :--- | :--- | :--- |
| **UI & Input** | `void print_banner(void);` | Prints application title banner on startup |
| **UI & Input** | `void print_line(int width);` | Prints horizontal table divider of width `width` |
| **UI & Input** | `void clear_input_buffer(void);` | Flushes remaining characters up to `'\n'` or `EOF` |
| **UI & Input** | `int read_line_trimmed(char buf[], int size);` | Safe `fgets()` wrapper that strips trailing `\r\n` |
| **UI & Input** | `int print_menu(const char user_id[]);` | Displays active user badge (`user_id`) and returns menu choice (`0–9`) |
| **Auth** | `unsigned long hash_password_djb2(const char *str);` | Computes deterministic `djb2` hash (`unsigned long`) for password storage |
| **Auth** | `int is_valid_user_id(const char *user_id);` | Enforces `1..31` chars matching `[A-Za-z0-9_-]` (filename-safe, no `\|` or spaces) |
| **Auth** | `int user_exists(const char *users_file, const char *user_id);` | Checks `users.txt` for duplicate `user_id` before registration |
| **Auth** | `int register_user(const char *users_file, char out_user_id[]);` | Registers new user, appends `user_id\|hash` to `users.txt`, returns `1` on success |
| **Auth** | `int login_user(const char *users_file, char out_user_id[]);` | Verifies `user_id` and `djb2` hash against `users.txt`, returns `1` on success |
| **Auth** | `int auth_portal(const char *users_file, char out_user_id[]);` | Runs `1. Login / 2. Register / 0. Exit` loop; returns `1` if authenticated, `0` to exit |
| **Metrics** | `double calculate_average(Player p);` | Returns `-1.0` if `p.times_out == 0`, else `(double)p.runs / p.times_out` |
| **Metrics** | `double calculate_strike_rate(Player p);` | Returns `-1.0` if `p.balls_faced == 0`, else `((double)p.runs / p.balls_faced) * 100.0` |
| **Metrics** | `double calculate_economy_rate(Player p);` | Returns `-1.0` if `p.balls_bowled == 0`, else `(p.runs_conceded * 6.0) / p.balls_bowled` |
| **Metrics** | `const char *get_player_role(Player p);` | Returns `"ALL"`, `"BAT"`, `"BOWL"`, or `"-"` from `innings` and `bowling_innings` |
| **CRUD & Views** | `void add_player(Player team[], int *player_count);` | Validates batting + bowling inputs and stores unified `Player` struct at `team[*player_count]` |
| **CRUD & Views** | `void display_player_card(Player p);` | Prints detailed single-player card (batting + bowling + overs `%d.%d` + undefined notes) |
| **CRUD & Views** | `void show_batting_metrics(const Player team[], int count);` | Tabular view of Batting Average & Strike Rate across players |
| **CRUD & Views** | `void show_bowling_metrics(const Player team[], int count);` | Tabular view of Overs (`%d.%d`), Wickets, Runs Conceded & Economy Rate |
| **Pagination** | `void show_paginated_roster(const Player team[], int count);` | `PAGE_SIZE = 10` compact directory with `[N]`, `[P]`, `[S]` inline search, and `[0]` |
| **Search** | `void find_player(int search_id, const Player team[], int count, int *found_index);` | **Output parameter (`*found_index`)** search by `team[i].id` |
| **Search** | `void find_player_by_name(const char query[], const Player team[], int count, int *found_index);` | Case-insensitive substring/exact search writing match index to `*found_index` |
| **Search** | `void search_player(const Player team[], int count);` | Prompts ID or Name mode, calls finder via `&found_index`, displays player card |
| **Leaderboards** | `int is_eligible_for_mode(Player p, int mode);` | Filters out `Undefined` / non-participating players for ranking modes `1–5` |
| **Leaderboards** | `double get_metric_for_mode(Player p, int mode);` | Extracts comparability metric (`avg`, `sr`, `runs`, `wickets`, or `econ`) |
| **Leaderboards** | `void show_top_five_menu(const Player team[], int count);` | Copies eligible players to `pool[]`, sorts Asc (Mode 5) or Desc (Modes 1–4), prints Top 5 |
| **Recursion** | `int find_highest_runs_recursive(const Player team[], int index, int count);` | **Recursive maximum** over `team[index .. count - 1]` |
| **Recursion** | `void show_highest_score(const Player team[], int count);` | Guards `count == 0`, invokes `find_highest_runs_recursive`, prints record holder(s) |
| **File I/O** | `void save_data(const char filename[], const Player team[], int count);` | Writes 10-column header line + pipe-delimited `Player` rows to `stats_<userid>.txt` |
| **File I/O** | `void load_data(const char filename[], Player team[], int *count);` | Reads via `fgets` + `sscanf`, skips header, supports 10-col V6 and 6-col V5 rows |
| **File I/O** | `void init_or_load_user_file(const char filename[], Player team[], int *count);` | Auto-creates `stats_<userid>.txt` with header if missing, else calls `load_data()` |
| **File I/O** | `void save_load_menu(const char filename[], Player team[], int *count);` | Interactive Save / Reload submenu bound to active user's `stats_<userid>.txt` |
