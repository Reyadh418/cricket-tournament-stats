//===============================================                               
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>
//===============================================                               

//===============================================
#define MAX_PLAYERS   100
#define NAME_LEN      50
#define USER_ID_LEN   32
#define PASS_LEN      64
#define FILE_PATH_LEN 64
#define PAGE_SIZE     10
#define USERS_FILE    "users.txt"
#define HEADER_LINE   "ID|Name|Innings|Runs|TimesOut|BallsFaced|BowlInn|Wickets|RunsConceded|BallsBowled"
//===============================================
typedef struct
{
    int id;
    char name[NAME_LEN];

//===============================================
    /* Batting statistics */
    int innings;
    int runs;
    int times_out;
    int balls_faced;
//===============================================

//===============================================
    /* Bowling statistics */
    int bowling_innings;
    int wickets;
    int runs_conceded;
    int balls_bowled;
//===============================================
} Player;

//===============================================
/* UI & Input helpers */
void print_banner(void);
void print_line(int width);
void clear_input_buffer(void);
void strip_newline(char *str);
int read_line_trimmed(char buf[], int size);
int print_menu(const char user_id[]);
//===============================================

//===============================================
/* Authentication & dynamic user file helpers */
uint32_t hash_password_djb2(const char *str);
int is_valid_user_id(const char *user_id);
int user_exists(const char *users_file, const char *user_id);
int register_user(const char *users_file, char out_user_id[]);
int login_user(const char *users_file, char out_user_id[]);
int auth_portal(const char *users_file, char out_user_id[]);
//===============================================

//===============================================
/* Metrics & role helpers */
double calculate_average(Player p);
double calculate_strike_rate(Player p);
double calculate_economy_rate(Player p);
const char *get_player_role(Player p);
void format_metric(double val, const char *na_label, char out[], size_t out_size);
//===============================================

//===============================================
/* Core player operations */
void display_player_card(Player p);
void add_player(Player team[], int *count);
void show_batting_metrics(const Player team[], int count);
void show_bowling_metrics(const Player team[], int count);
void show_paginated_roster(const Player team[], int count);
//===============================================

//===============================================
/* Search: (exact ID for duplicate check, partial multi-match sorted by ID asc) */
void find_player(int search_id, const Player team[], int count, int *found_index);
void find_players_by_id(const char search_id_str[], const Player team[], int count, int matches[], int *match_count);
int contains_ignore_case(const char text[], const char query[]);
void find_players_by_name(const char search_name[], const Player team[], int count, int matches[], int *match_count);
void display_search_results(const Player team[], const int matches[], int match_count);
void search_player(const Player team[], int count);
//===============================================

//===============================================
/* Leaderboards */
int is_eligible(Player p, int mode);
double metric_value(Player p, int mode);
void show_top_five(const Player team[], int count);
//===============================================

//===============================================
/* Recursion */
int find_highest_runs_recursive(const Player team[], int index, int count);
void show_highest_score(const Player team[], int count);
//===============================================

//===============================================
/* File I/O */
void save_data(const char *user_file, const Player team[], int count);
void load_data(const char *user_file, Player team[], int *count);
void init_or_load_user_file(const char *user_file, Player team[], int *count);
void save_load_menu(const char *user_file, Player team[], int *count);
//===============================================


int main(void)
{
    Player team[MAX_PLAYERS];
    int player_count = 0;
    char current_user_id[USER_ID_LEN];
    char user_file[FILE_PATH_LEN];

    print_banner();

    while (auth_portal(USERS_FILE, current_user_id))
    {
        player_count = 0;
        snprintf(user_file, sizeof(user_file), "stats_%s.txt", current_user_id);
        init_or_load_user_file(user_file, team, &player_count);

        int choice = 0;
        int logged_out = 0;

        do
        {
            choice = print_menu(current_user_id);

            switch (choice)
            {
                case 1:
                    add_player(team, &player_count);
                    break;
                case 2:
                    show_batting_metrics(team, player_count);
                    break;
                case 3:
                    show_bowling_metrics(team, player_count);
                    break;
                case 4:
                    show_paginated_roster(team, player_count);
                    break;
                case 5:
                    search_player(team, player_count);
                    break;
                case 6:
                    show_top_five(team, player_count);
                    break;
                case 7:
                    show_highest_score(team, player_count);
                    break;
                case 8:
                    save_load_menu(user_file, team, &player_count);
                    break;
                case 9:
                    save_data(user_file, team, player_count);
                    player_count = 0;
                    current_user_id[0] = '\0';
                    user_file[0] = '\0';
                    printf("Logged out successfully.\n");
                    logged_out = 1;
                    break;
                case 0:
                    save_data(user_file, team, player_count);
                    printf("Goodbye!\n");
                    return 0;
                default:
                    printf("Invalid choice. Please select 0-9.\n");
                    break;
            }
        } while (!logged_out && choice != 0);
    }

    printf("Goodbye!\n");
    return 0;
}

//==================== UI & Input Helpers ==================== 

void print_banner(void)
{
    printf("==========================================================================\n");
    printf("           CRICKET TOURNAMENT STATISTICS TRACKER                          \n");
    printf("==========================================================================\n");
}

void print_line(int width)
{
    for (int i = 0; i < width; i++)
    {
        putchar('-');
    }
    putchar('\n');
}

void clear_input_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

void strip_newline(char *str)
{
    str[strcspn(str, "\r\n")] = '\0';
}

int read_line_trimmed(char buf[], int size)
{
    if (fgets(buf, size, stdin) == NULL)
    {
        buf[0] = '\0';
        return 0;
    }

    if (strchr(buf, '\n') == NULL)
    {
        clear_input_buffer();
    }

    strip_newline(buf);
    return 1;
}

int print_menu(const char user_id[])
{
    int choice = -1;

    printf("\n==================== MAIN MENU [User: %s] ====================\n", user_id);
    printf("1. Add Player Performance (Batting & Bowling)\n");
    printf("2. Batting Metrics (Average & Strike Rate)\n");
    printf("3. Bowling Metrics (Overs, Wickets & Economy Rate)\n");
    printf("4. Full Player Roster (Paginated)\n");
    printf("5. Search Player (Partial ID or Name, sorted by ID)\n");
    printf("6. Top 5 Leaderboards (Batsmen & Bowlers)\n");
    printf("7. Highest Individual Total Runs (Recursive)\n");
    printf("8. Save & Load User Data\n");
    printf("9. Logout / Switch User\n");
    printf("0. Save & Exit\n");
    printf("Choose option (0-9): ");

    if (scanf("%d", &choice) != 1)
    {
        clear_input_buffer();
        return -1;
    }
    clear_input_buffer();
    return choice;
}

//==================== Authentication Subsystem ====================(For Mahmudul: Ei part baad de. EIta ami dekhtasi, tui bujhbi na, sure😪)

uint32_t hash_password_djb2(const char *str)
{
    uint32_t hash = 5381U;
    int c;

    while ((c = (unsigned char)*str++) != 0)
    {
        hash = ((hash << 5) + hash) + (uint32_t)c;
    }

    return hash;
}

int is_valid_user_id(const char *user_id)
{
    size_t len = strlen(user_id);
    if (len == 0 || len >= USER_ID_LEN)
    {
        return 0;
    }

    for (size_t i = 0; i < len; i++)
    {
        unsigned char c = (unsigned char)user_id[i];
        if (!isalnum(c) && c != '_' && c != '-')
        {
            return 0;
        }
    }
    return 1;
}

int user_exists(const char *users_file, const char *user_id)
{
    FILE *fp = fopen(users_file, "r");
    if (fp == NULL)
    {
        return 0;
    }

    char line[128];
    char stored_id[USER_ID_LEN];
    unsigned long stored_hash = 0;

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (sscanf(line, "%31[^|]|%lu", stored_id, &stored_hash) == 2)
        {
            if (strcmp(stored_id, user_id) == 0)
            {
                fclose(fp);
                return 1;
            }
        }
    }

    fclose(fp);
    return 0;
}

int register_user(const char *users_file, char out_user_id[])
{
    char user_id[USER_ID_LEN];
    char password[PASS_LEN];

    printf("\n--- Register New User ---\n");
    printf("Enter User ID (letters, digits, '_' or '-', max %d chars): ", USER_ID_LEN - 1);
    if (!read_line_trimmed(user_id, sizeof(user_id)) || !is_valid_user_id(user_id))
    {
        printf("Invalid User ID. Use only A-Z, a-z, 0-9, '_', or '-'.\n");
        return 0;
    }

    if (user_exists(users_file, user_id))
    {
        printf("User ID '%s' already exists. Please choose another.\n", user_id);
        return 0;
    }

    printf("Enter Password: ");
    if (!read_line_trimmed(password, sizeof(password)) || strlen(password) == 0)
    {
        printf("Password cannot be empty.\n");
        return 0;
    }

    FILE *fp = fopen(users_file, "a");
    if (fp == NULL)
    {
        printf("Error: Could not open '%s' for writing.\n", users_file);
        return 0;
    }

    uint32_t hash = hash_password_djb2(password);
    fprintf(fp, "%s|%lu\n", user_id, (unsigned long)hash);
    fclose(fp);

    strncpy(out_user_id, user_id, USER_ID_LEN - 1);
    out_user_id[USER_ID_LEN - 1] = '\0';
    printf("Registered user '%s' successfully.\n", out_user_id);
    return 1;
}

int login_user(const char *users_file, char out_user_id[])
{
    char user_id[USER_ID_LEN];
    char password[PASS_LEN];

    printf("\n--- Login ---\n");
    printf("Enter User ID: ");
    if (!read_line_trimmed(user_id, sizeof(user_id)) || strlen(user_id) == 0)
    {
        printf("Invalid User ID.\n");
        return 0;
    }

    printf("Enter Password: ");
    if (!read_line_trimmed(password, sizeof(password)) || strlen(password) == 0)
    {
        printf("Invalid Password.\n");
        return 0;
    }

    FILE *fp = fopen(users_file, "r");
    if (fp == NULL)
    {
        printf("No registered users found yet. Please register first.\n");
        return 0;
    }

    uint32_t input_hash = hash_password_djb2(password);
    char line[128];
    char stored_id[USER_ID_LEN];
    unsigned long stored_hash = 0;

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (sscanf(line, "%31[^|]|%lu", stored_id, &stored_hash) == 2)
        {
            if (strcmp(stored_id, user_id) == 0)
            {
                fclose(fp);
                if ((uint32_t)stored_hash == input_hash)
                {
                    strncpy(out_user_id, user_id, USER_ID_LEN - 1);
                    out_user_id[USER_ID_LEN - 1] = '\0';
                    printf("Welcome back, '%s'!\n", out_user_id);
                    return 1;
                }
                else
                {
                    printf("Incorrect password.\n");
                    return 0;
                }
            }
        }
    }

    fclose(fp);
    printf("User ID '%s' not found.\n", user_id);
    return 0;
}

int auth_portal(const char *users_file, char out_user_id[])
{
    int choice = -1;

    while (1)
    {
        printf("\n--- Authentication Portal ---\n");
        printf("1. Login\n");
        printf("2. Register New User\n");
        printf("0. Exit\n");
        printf("Choose option (0-2): ");

        if (scanf("%d", &choice) != 1)
        {
            clear_input_buffer();
            printf("Invalid selection. Please enter 0, 1, or 2.\n");
            continue;
        }
        clear_input_buffer();

        if (choice == 1)
        {
            if (login_user(users_file, out_user_id))
            {
                return 1;
            }
        }
        else if (choice == 2)
        {
            if (register_user(users_file, out_user_id))
            {
                return 1;
            }
        }
        else if (choice == 0)
        {
            return 0;
        }
        else
        {
            printf("Invalid selection. Please enter 0, 1, or 2.\n");
        }
    }
}

//==================== Metrics & Role Helpers ==================== (For Mahmudul: Eidi tor kaj. Purata tui korbi.)

double calculate_average(Player p)
{
    if (p.times_out <= 0)
    {
        return -1.0;
    }
    return (double)p.runs / p.times_out;
}

double calculate_strike_rate(Player p)
{
    if (p.balls_faced <= 0)
    {
        return -1.0;
    }
    return ((double)p.runs / p.balls_faced) * 100.0;
}

double calculate_economy_rate(Player p)
{
    if (p.balls_bowled <= 0)
    {
        return -1.0;
    }
    return (p.runs_conceded * 6.0) / p.balls_bowled;
}

const char *get_player_role(Player p)
{
    if (p.innings > 0 && p.bowling_innings > 0)
    {
        return "ALL";
    }
    if (p.innings > 0)
    {
        return "BAT";
    }
    if (p.bowling_innings > 0)
    {
        return "BOWL";
    }
    return "-";
}

void format_metric(double val, const char *na_label, char out[], size_t out_size)
{
    if (val < 0.0)
    {
        snprintf(out, out_size, "%s", na_label);
    }
    else
    {
        snprintf(out, out_size, "%.2f", val);
    }
}

//==================== Core Player Operations ==================== (For Mahmudul: Ami ager version korechilam. New version tui korbi.)
void display_player_card(Player p)
{
    char avg_str[16], sr_str[16], econ_str[16], overs_str[16];

    format_metric(calculate_average(p), "Undefined", avg_str, sizeof(avg_str));
    format_metric(calculate_strike_rate(p), "N/A", sr_str, sizeof(sr_str));
    format_metric(calculate_economy_rate(p), "N/A", econ_str, sizeof(econ_str));
    snprintf(overs_str, sizeof(overs_str), "%d.%d", p.balls_bowled / 6, p.balls_bowled % 6);

    print_line(60);
    printf("Player ID  : %d\n", p.id);
    printf("Name       : %s\n", p.name);
    printf("Role       : %s\n", get_player_role(p));
    print_line(60);
    printf("Batting    : Inn=%d | Runs=%d | Outs=%d | Balls=%d\n",
           p.innings, p.runs, p.times_out, p.balls_faced);
    printf("             Avg=%s | Strike Rate=%s\n", avg_str, sr_str);
    printf("Bowling    : Inn=%d | Wkts=%d | Runs Given=%d | Overs=%s (%d balls)\n",
           p.bowling_innings, p.wickets, p.runs_conceded, overs_str, p.balls_bowled);
    printf("             Economy Rate=%s\n", econ_str);
    print_line(60);

    if (p.innings > 0 && p.times_out == 0)
    {
        printf("Note: Batting average is undefined (player has never been out).\n");
    }
}

void add_player(Player team[], int *count)
{
    if (*count >= MAX_PLAYERS)
    {
        printf("Roster is full! Cannot add more players (max %d).\n", MAX_PLAYERS);
        return;
    }

    Player p = {0};
    int found_idx = -1;

    printf("\n----- Add Player Batting & Bowling Performance -----\n");

    do
    {
        printf("Enter Player ID (positive integer): ");
        if (scanf("%d", &p.id) != 1)
        {
            clear_input_buffer();
            p.id = -1;
        }
        else
        {
            clear_input_buffer();
        }

        find_player(p.id, team, *count, &found_idx);
        if (p.id <= 0 || found_idx != -1)
        {
            printf("Invalid or duplicate ID. Please try again.\n");
        }
    } while (p.id <= 0 || found_idx != -1);

    int has_pipe = 0;
    do
    {
        has_pipe = 0;
        printf("Enter Player Name (non-empty, no '|'): ");
        read_line_trimmed(p.name, sizeof(p.name));

        for (int i = 0; p.name[i] != '\0'; i++)
        {
            if (p.name[i] == '|')
            {
                has_pipe = 1;
                break;
            }
        }

        if (strlen(p.name) == 0 || has_pipe)
        {
            printf("Invalid name! Must be non-empty and must not contain '|'.\n");
        }
    } while (strlen(p.name) == 0 || has_pipe);

    int valid_bat = 0;
    while (!valid_bat)
    {
        printf("\n--- Batting Stats ---\n");
        printf("Enter Batting Innings: ");
        int ok1 = (scanf("%d", &p.innings) == 1);
        clear_input_buffer();

        if (!ok1 || p.innings < 0)
        {
            printf("Invalid batting innings.\n");
            continue;
        }

        if (p.innings == 0)
        {
            p.runs = 0;
            p.times_out = 0;
            p.balls_faced = 0;
            valid_bat = 1;
            break;
        }

        printf("Enter Total Runs: ");
        int ok2 = (scanf("%d", &p.runs) == 1);
        clear_input_buffer();

        printf("Enter Times Out: ");
        int ok3 = (scanf("%d", &p.times_out) == 1);
        clear_input_buffer();

        printf("Enter Balls Faced: ");
        int ok4 = (scanf("%d", &p.balls_faced) == 1);
        clear_input_buffer();

        if (ok2 && ok3 && ok4 &&
            p.runs >= 0 &&
            p.times_out >= 0 && p.times_out <= p.innings &&
            p.balls_faced >= 0)
        {
            valid_bat = 1;
        }
        else
        {
            printf("Invalid batting stats (runs/balls >= 0, 0 <= times out <= innings).\n");
        }
    }

    int valid_bowl = 0;
    while (!valid_bowl)
    {
        printf("\n--- Bowling Stats ---\n");
        printf("Enter Bowling Innings: ");
        int ok1 = (scanf("%d", &p.bowling_innings) == 1);
        clear_input_buffer();

        if (!ok1 || p.bowling_innings < 0)
        {
            printf("Invalid bowling innings.\n");
            continue;
        }

        if (p.bowling_innings == 0)
        {
            p.wickets = 0;
            p.runs_conceded = 0;
            p.balls_bowled = 0;
            valid_bowl = 1;
            break;
        }

        printf("Enter Wickets Taken: ");
        int ok2 = (scanf("%d", &p.wickets) == 1);
        clear_input_buffer();

        printf("Enter Runs Conceded: ");
        int ok3 = (scanf("%d", &p.runs_conceded) == 1);
        clear_input_buffer();

        printf("Enter Balls Bowled: ");
        int ok4 = (scanf("%d", &p.balls_bowled) == 1);
        clear_input_buffer();

        if (ok2 && ok3 && ok4 &&
            p.wickets >= 0 && p.runs_conceded >= 0 && p.balls_bowled >= 0)
        {
            valid_bowl = 1;
        }
        else
        {
            printf("Invalid bowling stats (all values must be >= 0).\n");
        }
    }

    team[*count] = p;
    (*count)++;

    printf("\n--- Player Record Saved ---\n");
    display_player_card(p);
    printf("Player added successfully.\n");
}

void show_batting_metrics(const Player team[], int count)
{
    if (count == 0)
    {
        printf("\nNo player records in database.\n");
        return;
    }

    printf("\n--- Batting Metrics (Average & Strike Rate) ---\n");
    print_line(88);
    printf("| %-6s | %-18s | %-5s | %-6s | %-5s | %-6s | %-10s | %-10s |\n",
           "ID", "Name", "Inn", "Runs", "Outs", "Balls", "Average", "StrikeRate");
    print_line(88);

    int shown = 0;
    for (int i = 0; i < count; i++)
    {
        if (team[i].innings == 0)
        {
            continue;
        }
        char avg_str[16], sr_str[16];
        format_metric(calculate_average(team[i]), "Undefined", avg_str, sizeof(avg_str));
        format_metric(calculate_strike_rate(team[i]), "N/A", sr_str, sizeof(sr_str));

        printf("| %-6d | %-18.18s | %-5d | %-6d | %-5d | %-6d | %-10s | %-10s |\n",
               team[i].id, team[i].name, team[i].innings, team[i].runs,
               team[i].times_out, team[i].balls_faced, avg_str, sr_str);
        shown++;
    }

    if (shown == 0)
    {
        printf("| %-84s |\n", "No players have batting innings yet.");
    }
    print_line(88);
}

void show_bowling_metrics(const Player team[], int count)
{
    if (count == 0)
    {
        printf("\nNo player records in database.\n");
        return;
    }

    printf("\n--- Bowling Metrics (Overs, Wickets & Economy Rate) ---\n");
    print_line(82);
    printf("| %-6s | %-18s | %-5s | %-6s | %-8s | %-7s | %-10s |\n",
           "ID", "Name", "Inn", "Wkts", "RunsGvn", "Overs", "Economy");
    print_line(82);

    int shown = 0;
    for (int i = 0; i < count; i++)
    {
        if (team[i].bowling_innings == 0)
        {
            continue;
        }
        char econ_str[16], overs_str[16];
        format_metric(calculate_economy_rate(team[i]), "N/A", econ_str, sizeof(econ_str));
        snprintf(overs_str, sizeof(overs_str), "%d.%d", team[i].balls_bowled / 6, team[i].balls_bowled % 6);

        printf("| %-6d | %-18.18s | %-5d | %-6d | %-8d | %-7s | %-10s |\n",
               team[i].id, team[i].name, team[i].bowling_innings,
               team[i].wickets, team[i].runs_conceded, overs_str, econ_str);
        shown++;
    }

    if (shown == 0)
    {
        printf("| %-78s |\n", "No players have bowling innings yet.");
    }
    print_line(82);
}

void show_paginated_roster(const Player team[], int count)
{
    if (count == 0)
    {
        printf("\nNo players in database.\n");
        return;
    }

    int page = 0;
    int total_pages = (count + PAGE_SIZE - 1) / PAGE_SIZE;
    char cmd_buf[16];

    while (1)
    {
        int start = page * PAGE_SIZE;
        int end = start + PAGE_SIZE;
        if (end > count)
        {
            end = count;
        }

        printf("\n--- Full Player Roster (Page %d/%d) ---\n", page + 1, total_pages);
        print_line(78);
        printf("| %-5s | %-18s | %-4s | %-6s | %-7s | %-5s | %-7s | %-7s |\n",
               "ID", "Name", "Role", "Runs", "Avg", "Wkts", "Overs", "Econ");
        print_line(78);

        for (int i = start; i < end; i++)
        {
            char avg_str[16], econ_str[16], overs_str[16];
            format_metric(calculate_average(team[i]), "Undef.", avg_str, sizeof(avg_str));
            format_metric(calculate_economy_rate(team[i]), "N/A", econ_str, sizeof(econ_str));
            snprintf(overs_str, sizeof(overs_str), "%d.%d", team[i].balls_bowled / 6, team[i].balls_bowled % 6);

            printf("| %-5d | %-18.18s | %-4s | %6d | %7s | %5d | %7s | %7s |\n",
                   team[i].id, team[i].name, get_player_role(team[i]),
                   team[i].runs, avg_str, team[i].wickets, overs_str, econ_str);
        }
        print_line(78);
        printf("Showing %d-%d of %d | [N] Next  [P] Prev  [S] Search  [0] Back: ",
               start + 1, end, count);

        if (!read_line_trimmed(cmd_buf, sizeof(cmd_buf)))
        {
            return;
        }

        char cmd = (char)toupper((unsigned char)cmd_buf[0]);
        if (cmd == 'N')
        {
            if (page + 1 < total_pages)
            {
                page++;
            }
            else
            {
                printf("Already on the last page.\n");
            }
        }
        else if (cmd == 'P')
        {
            if (page > 0)
            {
                page--;
            }
            else
            {
                printf("Already on the first page.\n");
            }
        }
        else if (cmd == 'S')
        {
            search_player(team, count);
        }
        else if (cmd == '0')
        {
            return;
        }
        else
        {
            printf("Invalid command. Use N, P, S, or 0.\n");
        }
    }
}

//==================== Search Subsystem ====================

void find_player(int search_id, const Player team[], int count, int *found_index)
{
    *found_index = -1;
    for (int i = 0; i < count; i++)
    {
        if (team[i].id == search_id)
        {
            *found_index = i;
            break;
        }
    }
}

void find_players_by_id(const char search_id_str[], const Player team[], int count, int matches[], int *match_count)
{
    char id_str[16];
    *match_count = 0;

    for (int i = 0; i < count; i++)
    {
        snprintf(id_str, sizeof(id_str), "%d", team[i].id);
        if (strstr(id_str, search_id_str) != NULL)
        {
            matches[*match_count] = i;
            (*match_count)++;
        }
    }
}

int contains_ignore_case(const char text[], const char query[])
{
    char lower_text[NAME_LEN];
    char lower_query[NAME_LEN];
    int i;

    for (i = 0; text[i] != '\0' && i < NAME_LEN - 1; i++)
    {
        lower_text[i] = (char)tolower((unsigned char)text[i]);
    }
    lower_text[i] = '\0';

    for (i = 0; query[i] != '\0' && i < NAME_LEN - 1; i++)
    {
        lower_query[i] = (char)tolower((unsigned char)query[i]);
    }
    lower_query[i] = '\0';

    return strstr(lower_text, lower_query) != NULL;
}

void find_players_by_name(const char search_name[], const Player team[], int count, int matches[], int *match_count)
{
    *match_count = 0;
    for (int i = 0; i < count; i++)
    {
        if (contains_ignore_case(team[i].name, search_name))
        {
            matches[*match_count] = i;
            (*match_count)++;
        }
    }
}

void display_search_results(const Player team[], const int matches[], int match_count)
{
    if (match_count == 0)
    {
        printf("No matching players found.\n");
        return;
    }

    int sorted_matches[MAX_PLAYERS];
    for (int i = 0; i < match_count; i++)
    {
        sorted_matches[i] = matches[i];
    }

// Sort matched indices by Player ID ascending (small to big)
    for (int i = 0; i < match_count - 1; i++)
    {
        for (int j = 0; j < match_count - 1 - i; j++)
        {
            if (team[sorted_matches[j]].id > team[sorted_matches[j + 1]].id)
            {
                int temp = sorted_matches[j];
                sorted_matches[j] = sorted_matches[j + 1];
                sorted_matches[j + 1] = temp;
            }
        }
    }

    if (match_count == 1)
    {
        printf("\n--- Player Found ---\n");
    }
    else
    {
        printf("\n--- Found %d Matching Players (Sorted by ID) ---\n", match_count);
    }

    print_line(98);
    printf("| %-5s | %-18s | %-4s | %-6s | %-9s | %-8s | %-5s | %-7s | %-8s |\n",
           "ID", "Name", "Role", "Runs", "Avg", "SR", "Wkts", "Overs", "Econ");
    print_line(98);

    for (int k = 0; k < match_count; k++)
    {
        Player p = team[sorted_matches[k]];
        char avg_str[16], sr_str[16], econ_str[16], overs_str[16];

        format_metric(calculate_average(p), "Undefined", avg_str, sizeof(avg_str));
        format_metric(calculate_strike_rate(p), "N/A", sr_str, sizeof(sr_str));
        format_metric(calculate_economy_rate(p), "N/A", econ_str, sizeof(econ_str));
        snprintf(overs_str, sizeof(overs_str), "%d.%d", p.balls_bowled / 6, p.balls_bowled % 6);

        printf("| %-5d | %-18.18s | %-4s | %6d | %9s | %8s | %5d | %7s | %8s |\n",
               p.id, p.name, get_player_role(p), p.runs, avg_str, sr_str,
               p.wickets, overs_str, econ_str);
    }

    print_line(98);
}

void search_player(const Player team[], int count)
{
    if (count == 0)
    {
        printf("\nNo player records in database.\n");
        return;
    }

    int search_mode = 0;
    int matches[MAX_PLAYERS];
    int match_count = 0;

    printf("\n--- Search Player ---\n");
    printf("1. Search by Player ID (exact or partial)\n");
    printf("2. Search by Player Name (first, last, or partial)\n");
    printf("Choose option (1-2): ");

    if (scanf("%d", &search_mode) != 1)
    {
        clear_input_buffer();
        printf("Invalid selection.\n");
        return;
    }
    clear_input_buffer();

    if (search_mode == 1)
    {
        char search_id_str[16];
        printf("Enter Player ID (or part of it): ");
        if (!read_line_trimmed(search_id_str, sizeof(search_id_str)) || strlen(search_id_str) == 0)
        {
            printf("Invalid Player ID.\n");
            return;
        }

        for (int i = 0; search_id_str[i] != '\0'; i++)
        {
            if (!isdigit((unsigned char)search_id_str[i]))
            {
                printf("Invalid Player ID. Please enter digits only.\n");
                return;
            }
        }

        find_players_by_id(search_id_str, team, count, matches, &match_count);
        display_search_results(team, matches, match_count);
    }
    else if (search_mode == 2)
    {
        char search_name[NAME_LEN];
        printf("Enter Player Name (or part of it): ");
        if (!read_line_trimmed(search_name, sizeof(search_name)) || strlen(search_name) == 0)
        {
            printf("Invalid search name.\n");
            return;
        }

        find_players_by_name(search_name, team, count, matches, &match_count);
        display_search_results(team, matches, match_count);
    }
    else
    {
        printf("Invalid search option.\n");
    }
}

//==================== Leaderboards Subsystem ====================

int is_eligible(Player p, int mode)
{
    switch (mode)
    {
        case 1: return p.times_out > 0;
        case 2: return p.balls_faced > 0;
        case 3: return p.innings > 0;
        case 4: return p.bowling_innings > 0;
        case 5: return p.balls_bowled > 0;
        default: return 0;
    }
}

double metric_value(Player p, int mode)
{
    switch (mode)
    {
        case 1: return calculate_average(p);
        case 2: return calculate_strike_rate(p);
        case 3: return (double)p.runs;
        case 4: return (double)p.wickets;
        case 5: return calculate_economy_rate(p);
        default: return 0.0;
    }
}

void show_top_five(const Player team[], int count)
{
    if (count == 0)
    {
        printf("\nNo player records in database.\n");
        return;
    }

    int mode = 0;
    printf("\n--- Top 5 Leaderboards ---\n");
    printf("Batsmen:  [1] Batting Avg   [2] Strike Rate   [3] Total Runs\n");
    printf("Bowlers:  [4] Wickets       [5] Economy Rate (Lowest First)\n");
    printf("Select Ranking Mode (1-5): ");

    if (scanf("%d", &mode) != 1 || mode < 1 || mode > 5)
    {
        clear_input_buffer();
        printf("Invalid selection.\n");
        return;
    }
    clear_input_buffer();

    Player pool[MAX_PLAYERS];
    int pool_count = 0;
    for (int k = 0; k < count; k++)
    {
        if (is_eligible(team[k], mode))
        {
            pool[pool_count++] = team[k];
        }
    }

    if (pool_count == 0)
    {
        printf("No eligible players for this leaderboard.\n");
        return;
    }

    for (int i = 0; i < pool_count - 1; i++)
    {
        for (int j = 0; j < pool_count - 1 - i; j++)
        {
            double v1 = metric_value(pool[j], mode);
            double v2 = metric_value(pool[j + 1], mode);

            if ((mode == 5 && v1 > v2) || (mode != 5 && v1 < v2))
            {
                Player tmp = pool[j];
                pool[j] = pool[j + 1];
                pool[j + 1] = tmp;
            }
        }
    }

    const char *titles[] = {
        "",
        "Top 5 Batsmen by Batting Average",
        "Top 5 Batsmen by Strike Rate",
        "Top 5 Batsmen by Total Runs",
        "Top 5 Bowlers by Wickets",
        "Top 5 Bowlers by Economy Rate (Lowest First)"
    };

    int limit = (pool_count < 5) ? pool_count : 5;
    printf("\n--- %s ---\n", titles[mode]);
    print_line(54);
    printf("| %-4s | %-6s | %-20s | %-12s |\n", "Rank", "ID", "Name", "Value");
    print_line(54);

    for (int i = 0; i < limit; i++)
    {
        double val = metric_value(pool[i], mode);
        if (mode == 3 || mode == 4)
        {
            printf("| %-4d | %-6d | %-20.20s | %-12.0f |\n",
                   i + 1, pool[i].id, pool[i].name, val);
        }
        else
        {
            printf("| %-4d | %-6d | %-20.20s | %-12.2f |\n",
                   i + 1, pool[i].id, pool[i].name, val);
        }
    }
    print_line(54);
}

//==================== Recursion Subsystem ==================== (For Mahmudul: Eidi tor kaj. Purata tui korbi.)

int find_highest_runs_recursive(const Player team[], int index, int count)
{
    if (index == count - 1)
    {
        return team[index].runs;
    }

    int rest_max = find_highest_runs_recursive(team, index + 1, count);
    return (team[index].runs > rest_max) ? team[index].runs : rest_max;
}

void show_highest_score(const Player team[], int count)
{
    if (count == 0)
    {
        printf("\nNo player records in database.\n");
        return;
    }

    int max_runs = find_highest_runs_recursive(team, 0, count);
    printf("\n--- Highest Individual Total Runs (Recursive) ---\n");
    printf("Highest Total Runs: %d\n", max_runs);
    print_line(50);
    printf("| %-6s | %-20s | %-6s | %-6s |\n", "ID", "Name", "Inn", "Runs");
    print_line(50);

    for (int i = 0; i < count; i++)
    {
        if (team[i].runs == max_runs)
        {
            printf("| %-6d | %-20.20s | %-6d | %-6d |\n",
                   team[i].id, team[i].name, team[i].innings, team[i].runs);
        }
    }
    print_line(50);
}

//==================== File I/O Subsystem ====================

void save_data(const char *user_file, const Player team[], int count)
{
    FILE *fp = fopen(user_file, "w");
    if (fp == NULL)
    {
        printf("Error: Could not open '%s' for writing.\n", user_file);
        return;
    }

    fprintf(fp, "%s\n", HEADER_LINE);
    for (int i = 0; i < count; i++)
    {
        fprintf(fp, "%d|%s|%d|%d|%d|%d|%d|%d|%d|%d\n",
                team[i].id, team[i].name,
                team[i].innings, team[i].runs, team[i].times_out, team[i].balls_faced,
                team[i].bowling_innings, team[i].wickets, team[i].runs_conceded, team[i].balls_bowled);
    }

    fclose(fp);
    printf("Saved %d record(s) to '%s'.\n", count, user_file);
}

void load_data(const char *user_file, Player team[], int *count)
{
    FILE *fp = fopen(user_file, "r");
    if (fp == NULL)
    {
        printf("Error: Could not open '%s' for reading.\n", user_file);
        return;
    }

    int loaded = 0;
    char line[256];

    while (loaded < MAX_PLAYERS && fgets(line, sizeof(line), fp) != NULL)
    {
        /* Skip header line, blank lines, or non-numeric comments */
        if (!isdigit((unsigned char)line[0]))
        {
            continue;
        }

        Player p = {0};
        int n = sscanf(line, "%d|%49[^|]|%d|%d|%d|%d|%d|%d|%d|%d",
                       &p.id, p.name,
                       &p.innings, &p.runs, &p.times_out, &p.balls_faced,
                       &p.bowling_innings, &p.wickets, &p.runs_conceded, &p.balls_bowled);

        if (n == 10 || n == 6)
        {
            if (n == 6)
            {
                p.bowling_innings = 0;
                p.wickets = 0;
                p.runs_conceded = 0;
                p.balls_bowled = 0;
            }
            team[loaded++] = p;
        }
    }

    fclose(fp);
    *count = loaded;
    printf("Loaded %d record(s) from '%s'.\n", *count, user_file);
}

void init_or_load_user_file(const char *user_file, Player team[], int *count)
{
    *count = 0;
    FILE *fp = fopen(user_file, "r");
    if (fp == NULL)
    {
        fp = fopen(user_file, "w");
        if (fp != NULL)
        {
            fprintf(fp, "%s\n", HEADER_LINE);
            fclose(fp);
            printf("Created new data file '%s'.\n", user_file);
        }
        else
        {
            printf("Error: Could not create '%s'.\n", user_file);
        }
        return;
    }

    fclose(fp);
    load_data(user_file, team, count);
}

void save_load_menu(const char *user_file, Player team[], int *count)
{
    int sub_choice = 0;

    printf("\n--- Save & Load [%s] ---\n", user_file);
    printf("1. Save records to %s\n", user_file);
    printf("2. Reload records from %s\n", user_file);
    printf("Choose option (1-2): ");

    if (scanf("%d", &sub_choice) != 1)
    {
        clear_input_buffer();
        printf("Invalid selection.\n");
        return;
    }
    clear_input_buffer();

    if (sub_choice == 1)
    {
        save_data(user_file, team, *count);
    }
    else if (sub_choice == 2)
    {
        load_data(user_file, team, count);
    }
    else
    {
        printf("Invalid selection.\n");
    }
}
