#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define HEADEER_LINE "ID|Name|Innings|Runs|TimesOut|BallsFaced|Bowlinn|Wickets|RunsConceded|BallsBowled"
typedef struct {
    int id;
    char name[50];
    int innings;
    int runs;
    int times_out;
    int balls_faced;
    int bowling_innings;
    int wickets;
    int runs_conceded;
    int balls_bowled;
} player;


void clear_input_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void strip_newline(char *str)
{
    str[strcspn(str, "\n")] = '\0';
}


void add_player(player_team[], int *count)
{
    if (*count >= MAX_PLAYERS)
    {
        printf("Roaster is full.\n");
        return ;
    }

    player p = {0};
    int found_idx = -1;

   printf("----- Add Player Batting & Bowling Performance -----\n");
   do
   {
       printf("Enter player ID :");
       if (scanf("%d", &p.id) != 1)
       {
           clear_input buffer();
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
      printf("Enter your Name (non-empty, no '|':");
      if(fgets(p.name, sizeof(p.name),stdin) == NULL)
        p.name[0] = '\0';

     strip_newline(p.name);
   for(int i=0; p.name[i] != '\0'; i++)
   {
       if(p.name[i] == '|')
       {
           has_pipe = 1;
           break;
       }
   }
   if (strlen(p.name) == 0 || has_pipe)
   {
       printf("Invalid name! Must be non-empty and must not contain.\n");
   }
  } while (strlen(p.name) == 0 || has_pipe);

   int valid_bat = 0;
   while (!valid_bat)
   {
       printf(" Batting stats   \n");
       printf("Enter Innings:");
       int ok1 = (scanf("%d", &p.innings) == 1);
       clear_input_buffer();

       printf("Enter Total Runs:");
       int ok2 = (scanf("%d", &p.runs) == 1);
       clear_input_buffer();

       printf("Enter Times Out: ");
       int ok3 = (scanf("%d", &p.times_out) == 1);
       clear_input_buffer();

       printf("Enter Balls Faced: ");
       int ok4 = (scanf("%d", &p.balls_faced) == 1);
       clear_input_buffer();

       if (ok1 && ok2 && ok3 && ok4 &&
            p.innings >= 0 && p.runs >= 0 &&
            p.times_out >= 0 && p.times_out <= p.innings &&
            p.balls_faced >= 0)
       {
          valid_bat = 1;
       }
       else
       {
           printf("Invalid batting stats.\n");
       }
   }

   int valid_bowl = 0;
    while (!valid_bowl)
    {
        printf("    Bowling Stats   ");
        printf("Enter Bowling Innings: ");
        int ok1 = (scanf("%d", &p.bowling_innings) == 1);
        clear_input_buffer();

        printf("Enter Wickets Taken: ");
        int ok2 = (scanf("%d", &p.wickets) == 1);
        clear_input_buffer();

        printf("Enter Runs Conceded: ");
        int ok3 = (scanf("%d", &p.runs_conceded) == 1);
        clear_input_buffer();

        printf("Enter Balls Bowled: ");
        int ok4 = (scanf("%d", &p.balls_bowled) == 1);
        clear_input_buffer();

        if (ok1 && ok2 && ok3 && ok4 &&
            p.bowling_innings >= 0 && p.wickets >= 0 &&
            p.runs_conceded >= 0 && p.balls_bowled >= 0 &&
            (p.bowling_innings > 0 || p.balls_bowled == 0))
        {
            valid_bowl = 1;
        }
        else
        {
            printf("Invalid bowling stats.\n");
        }

    }

    team[*count] = p;
    (*count)++;

    double avg = calculate_average(p);
    double sr = calculate_strike_rate(p);
    double econ = calculate_economy_rate(p);

    printf("        Player Record saved     \n");
    display_player_card(p, avg, sr, econ);
    printf("Player added successfully.\n");
}

double calculate_average(int runs, int times_out)
{
    if (times_out == 0)
    {
        return -1.0;
    }
    return (double) p.runs / p.times_out;
}

{
    if (balls_faced == 0)
    {
        return -1.0;
    }
    return ((double) p.runs / p.balls_faced) * 100.0;
}

double calculate_economy_rate(player p)
{
    if (p.balls_ balled <= 0)
    {
        return -1.0;
    }

    return (p.runs_conceded * 6.0)/ p.balls_bowled;
}

int is_eligible (player p, int mode)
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

double metric_value(player p,int mode)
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

void show_top_five(player team[], int count)
{
    if (count == 0)
    {
        printf("No record.\n");
        return ;
    }

    int mode = 0;
    printf("        Top 5 leaderboards      \n");
    printf("Batsmen:  [1]Batting avg  [2]Strike Rate  [3]Runs\n");
    printf("Bowlers:  [4]Wickets      [5]Economy (Lowest First)");
    printf("Select Ranking Mode (1-5)");

    if  (scanf(%d, &mode) != 1 || mode < 1 || mode > 5)
    {
        clear_input_buffer();
        printf("Invalid!\n");
        return;
    }
    clear_input_buffer();

    player pool[MAX_PLAYERS];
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
        printf("No eligible players.\n");
        return;
    }

    for (int i=0; i<pool_count-1; i++)
    {
        for (int j=0; j < pool_count-1; j++)
        {
            double v1 = metric_value(pool[j], mode);
            double v2 = metric_value(pool[j+1], mode);

            if ((mode == 5 && v1 > v2) || (mode != 5 && v1 < v2)
                {
                    player tmp = pool[j];
                    pool[j] = pool[j+1];
                    pool[j+1] = tmp;
                }
        }
    }

    const char *titles[] = {
        "",
        "Top 5 by Batting Average",
        "Top 5 by Strike Rate",
        "Top 5 by Total Runs",
        "Top 5 by Wickets",
        "Top 5 by Economy Rate (Lowest First)"
    };

    int limit = (pool_count < 5) ? pool_count : 5;
    printf("\n---%s---\n");
    print_line();
    printf("| %-4s | %-6s | %-20.20s | %-12s |\n", "Rank", "ID", "Name", "Value");
    print_line();

    for (int i=0; i < limit; i++)
    {
        double val = metric_value(pool[i], mode);
        if (mode == 3 || mode == 4)
            printf("| %-4d | %-6d | %-20.20s | %-12.0f |\n");
        else
            printf("| %-4d | %-6d | %-20.20s | %-12.0f |\n");
    }
    print_line();
}

void save_data(const char *user_file, player team[], int count)
{
    FILE *fp = fopen(user_file, "w");
    if (fp == NULL)
    {
        printf("Error opening user_file");
        return ;
    }
    fprintf(fp, "%s\n", HEADER_LINE);
    for (int i = 0; i < count; i++)
    {
        fprintf(fp, "%d|%s|%d|%d|%d|%d|%d|%d|%d|%d\n",team[i].id, team[i].name, team[i].innings, team[i].runs, team[i].times_out, team[i].balls_faced, team[i].bowling_innings, team[i].wickets, team[i].runs_conceded, team[i].balls_bowled);
    }
    fclose(fp);
    printf("Saved %d records '%s'.\n", count, user_file);
}


void init_or_load_user_file(const char *user_file, player team[], int *count)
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
            printf("Created new file '%s'.\n", user_file);
        }
        else
        {
            printf("Error: Could not create '%s'.\n");
        }
        return ;

    }

    char line[256];
    while (*count < MAX_PLAYERS && fgets(line, sizeof(line), fp) != NULL)
    {
        if(!isdigit((unsigned cahr)line[0]))

        {
            player p = {0};
            int n = sscanf(line, "%d|%49[^|]|%d|%d|%d|%d|%d|%d|%d|%d", &p.id, p.name, &p.innings, &p.runs, &p.times_out, &p.balls_faced, &p.bowling_innings, &p.wickets, &p.runs_conceded, &p.balls_bowled);
            if (n == 10 || n == 6)
            {
                if (n == 6)
                {
                    p.bowling_innings = 0;
                    p.wickiets = 0;
                    p.runs_conceded = 0;
                    p.balls_bowled = 0;
                }
                team[(*count)++] = p;
            }
        }

    }
}

