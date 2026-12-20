#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PLAYER 100
#define NAME_LEN 50
#define DATA_FILE "stats.txt"

void print_banner(void);
void print_line(void);
void clear_input_buffer(void);
int print_menu(void);
double calculate_average(int runs, int times_out);
double calculate_strike_rate(int runs, int balls_faced);
void display_player_stats(int player_id, const char name[], int innings, int runs, int times_out, int balls_faced, double batting_average, double strike_rate);
void display_search_results(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], const int matches[], int match_count);

void add_player(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int *player_count);
void show_averages(int ids[], char names[][NAME_LEN], int runs[], int times_out[], int balls_faced[], int player_count);
void show_strike_rates(int ids[], char names[][NAME_LEN], int runs[], int times_out[], int balls_faced[], int player_count);
void show_metrics(int ids[], char names[][NAME_LEN], int runs[], int times_out[], int balls_faced[], int player_count, int mode);

void find_player(int search_id, int ids[], int count, int *found_index);
void find_players_by_id(const char search_id_str[], int ids[], int count, int matches[], int *match_count);
int contains_ignore_case(const char text[], const char query[]);
void find_players_by_name(const char search_name[], char names[][NAME_LEN], int count, int matches[], int *match_count);
void search_player(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int player_count);

void swap_players(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int i, int j);
void show_top_five(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int player_count);

void save_data(const char filename[], int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int player_count);
void load_data(const char filename[], int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int *player_count);
void save_load_menu(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int *player_count);

int main(void)
{
    int ids[MAX_PLAYER];
    char names[MAX_PLAYER][NAME_LEN];
    int innings[MAX_PLAYER];
    int runs[MAX_PLAYER];
    int times_out[MAX_PLAYER];
    int balls_faced[MAX_PLAYER];
    int player_count = 0;
    int choice = 0;

    print_banner();
    load_data(DATA_FILE, ids, names, innings, runs, times_out, balls_faced, &player_count);

    do
    {
        choice = print_menu();

        switch (choice)
        {
            case 1:
                add_player(ids, names, innings, runs, times_out, balls_faced, &player_count);
                break;

            case 2:
                show_averages(ids, names, runs, times_out, balls_faced, player_count);
                break;

            case 3:
                show_strike_rates(ids, names, runs, times_out, balls_faced, player_count);
                break;

            case 4:
                search_player(ids, names, innings, runs, times_out, balls_faced, player_count);
                break;

            case 5:
                show_top_five(ids, names, innings, runs, times_out, balls_faced, player_count);
                break;

            case 6:
                save_load_menu(ids, names, innings, runs, times_out, balls_faced, &player_count);
                break;

            case 7:
                save_data(DATA_FILE, ids, names, innings, runs, times_out, balls_faced, player_count);
                printf("Exiting Cricket Tournament Statistics Tracker. Goodbye!\n");
                break;

            default:
                printf("Invalid choice! Please select an option between 1 and 7.\n");
                break;
        }
    } while (choice != 7);

    return 0;
}

void print_banner(void)
{
    printf("==============================================================================================\n");
    printf("                            CRICKET TOURNAMENT STATISTICS TRACKER                             \n");
    printf("==============================================================================================\n");
}

void print_line(void)
{
    printf("----------------------------------------------------------------------------------------------\n");
}

void clear_input_buffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

int print_menu(void)
{
    int choice = 0;

    printf("\n--- Main Menu ---\n");
    printf("1. Add a performance\n");
    printf("2. Batting averages\n");
    printf("3. Strike rates\n");
    printf("4. Search by player\n");
    printf("5. Top five by average\n");
    printf("6. Save & load\n");
    printf("7. Exit\n");
    printf("Enter your choice (1-7): ");

    if (scanf("%d", &choice) != 1)
    {
        clear_input_buffer();
        return -1;
    }

    return choice;
}

double calculate_average(int runs, int times_out)
{
    if (times_out == 0)
    {
        return -1.0;
    }
    return (double)runs / times_out;
}

double calculate_strike_rate(int runs, int balls_faced)
{
    if (balls_faced == 0)
    {
        return -1.0;
    }
    return ((double)runs / balls_faced) * 100.0;
}

void display_player_stats(int player_id, const char name[], int innings, int runs, int times_out, int balls_faced, double batting_average, double strike_rate)
{
    print_line();
    printf("| %-8s | %-18s | %-7s | %-6s | %-6s | %-6s | %-10s | %-11s |\n",
           "ID", "Name", "Innings", "Runs", "Outs", "Balls", "Average", "Strike Rate");
    print_line();
    printf("| %-8d | %-18.18s | %-7d | %-6d | %-6d | %-6d | ",
           player_id, name, innings, runs, times_out, balls_faced);

    if (times_out == 0)
    {
        printf("%-10s | ", "Undefined");
    }
    else
    {
        printf("%-10.2f | ", batting_average);
    }

    if (balls_faced == 0)
    {
        printf("%-11s |\n", "N/A");
    }
    else
    {
        printf("%-11.2f |\n", strike_rate);
    }
    print_line();
}

void add_player(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int *player_count)
{
    if (*player_count >= MAX_PLAYER)
    {
        printf("Database is full! Cannot add more players (max %d).\n", MAX_PLAYER);
        return;
    }

    int player_id = 0, ing = 0, r = 0, outs = 0, balls = 0, found_idx = -1;
    char name[NAME_LEN];

    printf("\n--- Enter Player Performance ---\n");

    printf("Enter Player ID\t\t: ");
    while (scanf("%d", &player_id) != 1 || player_id <= 0)
    {
        clear_input_buffer();
        printf("Invalid! Player ID must be positive. Try again: ");
    }

    find_player(player_id, ids, *player_count, &found_idx);
    while (player_id <= 0 || found_idx != -1)
    {
        printf("Invalid or duplicate Player ID. Enter another ID: ");
        while (scanf("%d", &player_id) != 1)
        {
            clear_input_buffer();
            printf("Invalid number. Enter Player ID: ");
        }
        find_player(player_id, ids, *player_count, &found_idx);
    }

    printf("Enter Player Name\t: ");
    scanf(" %49[^\n]", name);
    clear_input_buffer();

    printf("Enter Innings\t\t: ");
    while (scanf("%d", &ing) != 1 || ing < 0)
    {
        clear_input_buffer();
        printf("Innings cannot be negative. Try again: ");
    }

    printf("Enter Total Runs\t: ");
    while (scanf("%d", &r) != 1 || r < 0)
    {
        clear_input_buffer();
        printf("Runs cannot be negative. Try again: ");
    }

    printf("Enter Times Out\t\t: ");
    while (scanf("%d", &outs) != 1 || outs < 0 || outs > ing)
    {
        clear_input_buffer();
        printf("Invalid! Times out must be between 0 and %d. Try again: ", ing);
    }

    printf("Enter Balls Faced\t: ");
    while (scanf("%d", &balls) != 1 || balls < 0)
    {
        clear_input_buffer();
        printf("Balls faced cannot be negative. Try again: ");
    }

    int idx = *player_count;
    ids[idx] = player_id;
    strcpy(names[idx], name);
    innings[idx] = ing;
    runs[idx] = r;
    times_out[idx] = outs;
    balls_faced[idx] = balls;
    (*player_count)++;

    double avg = calculate_average(r, outs);
    double sr = calculate_strike_rate(r, balls);

    printf("\n--- Player Statistics Record ---\n");
    display_player_stats(player_id, name, ing, r, outs, balls, avg, sr);

    if (outs == 0)
    {
        printf("Note: Batting average is undefined (never out).\n");
    }
    if (balls == 0)
    {
        printf("Note: Strike rate is undefined (0 balls faced).\n");
    }
}

void show_averages(int ids[], char names[][NAME_LEN], int runs[], int times_out[], int balls_faced[], int player_count)
{
    show_metrics(ids, names, runs, times_out, balls_faced, player_count, 1);
}

void show_strike_rates(int ids[], char names[][NAME_LEN], int runs[], int times_out[], int balls_faced[], int player_count)
{
    show_metrics(ids, names, runs, times_out, balls_faced, player_count, 2);
}

void show_metrics(int ids[], char names[][NAME_LEN], int runs[], int times_out[], int balls_faced[], int player_count, int mode)
{
    if (player_count == 0)
    {
        printf("\nNo player records yet. Choose Option 1 to add a performance.\n");
        return;
    }

    printf("\n");
    print_line();
    if (mode == 1)
    {
        printf("| %-8s | %-18s | %-8s | %-8s | %-15s |\n", "ID", "Name", "Runs", "Outs", "Batting Average");
    }
    else
    {
        printf("| %-8s | %-18s | %-8s | %-8s | %-15s |\n", "ID", "Name", "Runs", "Balls", "Strike Rate");
    }
    print_line();

    for (int i = 0; i < player_count; i++)
    {
        if (mode == 1)
        {
            double val = calculate_average(runs[i], times_out[i]);
            if (val < 0.0)
            {
                printf("| %-8d | %-18s | %-8d | %-8d | %-15s |\n", ids[i], names[i], runs[i], times_out[i], "Undefined");
            }
            else
            {
                printf("| %-8d | %-18s | %-8d | %-8d | %-15.2f |\n", ids[i], names[i], runs[i], times_out[i], val);
            }
        }
        else
        {
            double val = calculate_strike_rate(runs[i], balls_faced[i]);
            if (val < 0.0)
            {
                printf("| %-8d | %-18s | %-8d | %-8d | %-15s |\n", ids[i], names[i], runs[i], balls_faced[i], "N/A");
            }
            else
            {
                printf("| %-8d | %-18s | %-8d | %-8d | %-15.2f |\n", ids[i], names[i], runs[i], balls_faced[i], val);
            }
        }
    }
    print_line();
}

void find_player(int search_id, int ids[], int count, int *found_index)
{
    *found_index = -1;
    for (int i = 0; i < count; i++)
    {
        if (ids[i] == search_id)
        {
            *found_index = i;
            break;
        }
    }
}

void find_players_by_id(const char search_id_str[], int ids[], int count, int matches[], int *match_count)
{
    char id_str[16];
    *match_count = 0;

    for (int i = 0; i < count; i++)
    {
        snprintf(id_str, sizeof(id_str), "%d", ids[i]);
        if (strstr(id_str, search_id_str) != NULL)
        {
            matches[*match_count] = i;
            (*match_count)++;
        }
    }
}

void display_search_results(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], const int matches[], int match_count)
{
    if (match_count == 0)
    {
        printf("No matching players found.\n");
        return;
    }

    int sorted_matches[MAX_PLAYER];
    for (int i = 0; i < match_count; i++)
    {
        sorted_matches[i] = matches[i];
    }

    /* Sort matched indices by Player ID ascending (small to big) */
    for (int i = 0; i < match_count - 1; i++)
    {
        for (int j = 0; j < match_count - 1 - i; j++)
        {
            if (ids[sorted_matches[j]] > ids[sorted_matches[j + 1]])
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
        printf("\n--- Found %d Matching Players ---\n", match_count);
    }

    print_line();
    printf("| %-8s | %-18s | %-7s | %-6s | %-6s | %-6s | %-10s | %-11s |\n",
           "ID", "Name", "Innings", "Runs", "Outs", "Balls", "Average", "Strike Rate");
    print_line();

    for (int k = 0; k < match_count; k++)
    {
        int idx = sorted_matches[k];
        double avg = calculate_average(runs[idx], times_out[idx]);
        double sr = calculate_strike_rate(runs[idx], balls_faced[idx]);

        printf("| %-8d | %-18.18s | %-7d | %-6d | %-6d | %-6d | ",
               ids[idx], names[idx], innings[idx], runs[idx], times_out[idx], balls_faced[idx]);

        if (times_out[idx] == 0)
        {
            printf("%-10s | ", "Undefined");
        }
        else
        {
            printf("%-10.2f | ", avg);
        }

        if (balls_faced[idx] == 0)
        {
            printf("%-11s |\n", "N/A");
        }
        else
        {
            printf("%-11.2f |\n", sr);
        }
    }

    print_line();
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

void find_players_by_name(const char search_name[], char names[][NAME_LEN], int count, int matches[], int *match_count)
{
    *match_count = 0;
    for (int i = 0; i < count; i++)
    {
        if (contains_ignore_case(names[i], search_name))
        {
            matches[*match_count] = i;
            (*match_count)++;
        }
    }
}

void search_player(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int player_count)
{
    if (player_count == 0)
    {
        printf("\nNo player records in database.\n");
        return;
    }

    int search_mode = 0;
    int matches[MAX_PLAYER];
    int match_count = 0;

    printf("\n--- Search by Player ---\n");
    printf("1. Search by Player ID (exact or partial)\n");
    printf("2. Search by Player Name (first, last, or partial)\n");
    printf("Choose option (1-2): ");

    if (scanf("%d", &search_mode) != 1)
    {
        clear_input_buffer();
        printf("Invalid selection.\n");
        return;
    }

    if (search_mode == 1)
    {
        char search_id_str[16];
        printf("Enter Player ID (or part of it): ");
        if (scanf(" %15s", search_id_str) != 1)
        {
            clear_input_buffer();
            printf("Invalid Player ID.\n");
            return;
        }
        clear_input_buffer();

        for (int i = 0; search_id_str[i] != '\0'; i++)
        {
            if (!isdigit((unsigned char)search_id_str[i]))
            {
                printf("Invalid Player ID. Please enter digits only.\n");
                return;
            }
        }

        find_players_by_id(search_id_str, ids, player_count, matches, &match_count);
        display_search_results(ids, names, innings, runs, times_out, balls_faced, matches, match_count);
    }
    else if (search_mode == 2)
    {
        char search_name[NAME_LEN];
        printf("Enter Player Name (or part of it): ");
        if (scanf(" %49[^\n]", search_name) != 1)
        {
            clear_input_buffer();
            printf("Invalid search name.\n");
            return;
        }
        clear_input_buffer();

        find_players_by_name(search_name, names, player_count, matches, &match_count);
        display_search_results(ids, names, innings, runs, times_out, balls_faced, matches, match_count);
    }
    else
    {
        printf("Invalid search option.\n");
    }
}

void swap_players(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int i, int j)
{
    int temp_int;
    char temp_name[NAME_LEN];

    temp_int = ids[i];
    ids[i] = ids[j];
    ids[j] = temp_int;

    strcpy(temp_name, names[i]);
    strcpy(names[i], names[j]);
    strcpy(names[j], temp_name);

    temp_int = innings[i];
    innings[i] = innings[j];
    innings[j] = temp_int;

    temp_int = runs[i];
    runs[i] = runs[j];
    runs[j] = temp_int;

    temp_int = times_out[i];
    times_out[i] = times_out[j];
    times_out[j] = temp_int;

    temp_int = balls_faced[i];
    balls_faced[i] = balls_faced[j];
    balls_faced[j] = temp_int;
}

void show_top_five(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int player_count)
{
    if (player_count == 0)
    {
        printf("\nNo player records yet. Choose Option 1 to add a performance.\n");
        return;
    }

    /* Bubble Sort descending by batting average; undefined averages (-1.0) sort last */
    for (int i = 0; i < player_count - 1; i++)
    {
        for (int j = 0; j < player_count - 1 - i; j++)
        {
            double avg1 = calculate_average(runs[j], times_out[j]);
            double avg2 = calculate_average(runs[j + 1], times_out[j + 1]);

            if (avg1 < avg2)
            {
                swap_players(ids, names, innings, runs, times_out, balls_faced, j, j + 1);
            }
        }
    }

    int limit = player_count < 5 ? player_count : 5;
    printf("\n--- Top %d Players by Batting Average ---\n", limit);
    print_line();
    printf("| %-4s | %-8s | %-18s | %-7s | %-6s | %-6s | %-10s | %-11s |\n",
           "Rank", "ID", "Name", "Innings", "Runs", "Outs", "Average", "Strike Rate");
    print_line();

    for (int i = 0; i < limit; i++)
    {
        double avg = calculate_average(runs[i], times_out[i]);
        double sr = calculate_strike_rate(runs[i], balls_faced[i]);

        printf("| %-4d | %-8d | %-18s | %-7d | %-6d | %-6d | ",
               i + 1, ids[i], names[i], innings[i], runs[i], times_out[i]);

        if (avg < 0.0)
        {
            printf("%-10s | ", "Undefined");
        }
        else
        {
            printf("%-10.2f | ", avg);
        }

        if (sr < 0.0)
        {
            printf("%-11s |\n", "N/A");
        }
        else
        {
            printf("%-11.2f |\n", sr);
        }
    }
    print_line();
}

void save_data(const char filename[], int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int player_count)
{
    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        printf("Error: Could not open '%s' for writing.\n", filename);
        return;
    }

    for (int i = 0; i < player_count; i++)
    {
        fprintf(fp, "%d|%s|%d|%d|%d|%d\n",
                ids[i], names[i], innings[i], runs[i], times_out[i], balls_faced[i]);
    }

    fclose(fp);
    printf("Saved %d player record(s) to '%s'.\n", player_count, filename);
}

void load_data(const char filename[], int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int *player_count)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("No existing data file ('%s') found. Starting with an empty database.\n", filename);
        return;
    }

    int count = 0;
    while (count < MAX_PLAYER &&
           fscanf(fp, "%d|%49[^|]|%d|%d|%d|%d\n",
                  &ids[count], names[count], &innings[count], &runs[count], &times_out[count], &balls_faced[count]) == 6)
    {
        count++;
    }

    fclose(fp);
    *player_count = count;
    printf("Loaded %d player record(s) from '%s'.\n", *player_count, filename);
}

void save_load_menu(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int *player_count)
{
    int sub_choice = 0;

    printf("\n--- Save & Load ---\n");
    printf("1. Save records to %s\n", DATA_FILE);
    printf("2. Load records from %s\n", DATA_FILE);
    printf("Choose option (1-2): ");

    if (scanf("%d", &sub_choice) != 1)
    {
        clear_input_buffer();
        printf("Invalid selection.\n");
        return;
    }

    if (sub_choice == 1)
    {
        save_data(DATA_FILE, ids, names, innings, runs, times_out, balls_faced, *player_count);
    }
    else if (sub_choice == 2)
    {
        load_data(DATA_FILE, ids, names, innings, runs, times_out, balls_faced, player_count);
    }
    else
    {
        printf("Invalid option.\n");
    }
}
