#include<stdio.h>
#include<string.h>
#define MAX_PLAYER 100
#define NAME_LEN 50

void print_banner(void);
void print_line(void);
int print_menu(void);
double calculate_average(int runs, int times_out);
double calculate_strike_rate(int runs, int balls_faced);
void display_player_stats(int player_id, const char name[], int innings, int runs, int times_out, int balls_faced, double batting_average, double strike_rate);

void add_player(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int *player_count);
void show_averages(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int player_count);
void show_strike_rates(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int player_count);
void show_metrics(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int player_count, int mode);
void search_player(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int player_count);
void find_player(int search_id, int ids[], int count, int *found_index);

int main(void)
{
    int ids[MAX_PLAYER];
    char names[][MAX_PLAYER];
    int innings[MAX_PLAYER];
    int runs[MAX_PLAYER];
    int times_out[MAX_PLAYER];
    int ball_faced[MAX_PLAYER];
    int player_count = 0;
    int choice = 0;

    print_banner();
    load_data("stats.txt",ids, names, innings, runs, times_out, ball_faced, player_count)
    do
    {
        choice = print_menu();

        sitch (choice)
        {
        case 1:
            add_player(ids, names, innings, runs, times_out, ball_faced, player_count);
            break;

        case 2:
            show_averages(ids, names, innings, runs, times_out, ball_faced, player_count);
            break;

        case 3;
            show_strike_rates(ids, names, innings, runs, times_out, ball_faced, player_count);
            break;

        case 4:
            search_player(ids, names, innings, runs, times_out, ball_faced, player_count);
            break;

        case 5:
            show_top_five(ids, names, innings, runs, times_out, ball_faced, player_count);
            break;

        case 6:
            save_load_menu(ids, names, innings, runs, times_out, ball_faced, &player_count);
            break:

         case 7;
             save_data("stats.txt",ids, names, innings, runs, times_out, ball_faced, player_count);
             printf("Goodbye.\n");
             break;

         default:
            printf("Invalid choice.\n");
            break;
        }
    }
    while(choice != 7);

    return 0;
}

void print_banner(void)
{
    printf("=======================================================================================\n");
    printf("                         CRICKET TOURNAMENT STATISTICS TRACKER                         \n");
    printf("=======================================================================================\n");
}

void print_line(void)
{
    printf("---------------------------------------------------------------------------------------\n");
}

int print_menu(void)
{
    int choice=0;

    printf("\n      Main Menu       \n");
    printf("1. Add a performance.\n");
    printf("2. Batting averages.\n");
    printf("3. Strike rates.\n");
    printf("4. Search by player.\n");
    printf("5. Top five by average.\n");
    printf("6. Save and load.\n");
    printf("7. Exit.\n");
    printf("Enter your choice (1-7):\n");
    scanf("%d", &choice);

    return choice;
}


void display_player_stats(int player_id, const char name[], int innings, int runs, int times_out, int ball_faced, double batting_average, double strike_rate)
{

    printf("| %-8s | %-15s | %-7s | %-6s | %-6s | %-6s | %-10s | %-11s |\n","id", "name", "innings", "runs", "outs", "balls", "average", "strike rate");

    printf("| %-8d | %-15s | %-7d | %-6d | %-6d | %-6d | ",player_id, name, innings, runs, times_out, ball_faced);

    if (times_out == 0)
    {
        printf("%-10s | ", "Undefined");
    }
    else
    {
        printf("%-10.2f | ", batting_average);
    }

    if (ball_faced == 0)
    {
        printf("%-11s |\n", "N/A");
    }
    else
    {
        printf("%-11.2f |\n", strike_rate);
    }

}


void add_player(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int ball_faces[], int *player_count)
{
    if(*player_count >= MAX_PLAYER)
    {
        printf("Cannot add players.\n");
        return;
    }

int player_id, ing, r, outs, balls, found_idx;
char name[NAME_LEN];


printf("-----Enter Player Prformance-----\n");
printf("Enter player ID:");
scanf("%d", &player_id);

find_player(player_id, ids, *player_count, &found_idx);
while(player_id <=0 || found_idx!= -1)
    {
     printf("Invalid. Enter player id:");
     scanf("%d",&player_id);
     find_player(player_id, ids, *player_count, &found_idx);
    }
  printf("Enter Player Name\t:");
  scanf("%49s",name);

  printf("Enter Innings\t\t:");
  scanf("%d",&ing);

  while (ing < 0)
  {
      printf("Invalid. Re-enter:");
      scanf("%d",&ing);
  }
      printf("Enter Total Runs:");
      scanf("%d", &r);
      while (r<0)
      {
        printf("Runs >= 0. Re-enter Runs: ");
        scanf("%d", &r);
      }

   printf("Enter Times Out\t\t:");
   scanf("%d", &outs);
   while (outs <0 || outs >ing)
   {
       printf("0<= outs <= %d. Re-enter Times Out:", ing);
       scanf("%d", &outs);
   }

   pirntf("Enter Balls Faced\t:");
   scanf("%d", &balls);
   while (balls <0)
   {
       printf("Balls >=0. Re-enter:");
       scanf("%d", &balls);
   }

   int i= *player_count;
   ids[i]= player_id;
   strcpy(names[i], name);
   innings[i] = ing;
   runs[i] = r;
   times_out[i] = outs;
   ball_faced[i] = balls;
   *player_count++;

  double avg = calculate_average(r, outs);
  double sr = calculate_strike_rate(r, balls);

  printf("\n--- Player Statistics Record ---\n");
    display_player_stats(player_id, name, ing, r, outs, balls, avg, sr);

 if(outs == 0)
 {
     printf("Batting average is undefined.\n");
 }
 if(balls == 0)
 {
     printf("Strike rate is undefined ".\n);
 }
}


double calculate_average(int runs ,int times_out)
{
    if(times_out == 0)
    {
        return -1.0;
    }

    return (double) runs / times_out;
}

double calculate_strike_rate(int runs, int ball_faced)
{
    if(ball_faced == 0)
    {
        return -1.0;
    }
    return ((double) runs / ball_faced) * 100.0;
}


void show_averages(int ids[], char[][NAME_LEN], int innings[], int runs[], int times_out[], int ball_faced[], int player_count)
{
    show_matrics(ids, names, innings, runs, times_out, ball_faced, player_count, 1);
}


void show_strikes_rates(int ids[], char[][NAME_LEN], int innings[], int runs[], int times_out[], int ball_faced[], int player_count)
{
   show_matrics(ids, names, innings, runs, times_out, ball_faced, player_count, 2);
}


void show_matrics(int ids[], char names[][NAME_LEN], int innings[], int times_out[], int ball_faced[], int player_count, int mode)
{
    if(player_count==0)
    {
        printf("\nNo records yet.\t\n");
        return ;
    }
    printf("\n");
    if(mode == 1 )
    {
        if (mode == 1)
    {
        printf("| %-8s | %-18s | %-8s | %-8s | %-15s |\n", "id", "name", "runs", "outs", "batting average");
    }
    else
    {
        printf("| %-8s | %-18s | %-8s | %-8s | %-15s |\n", "id", "name", "runs", "balls", "strike rate");
    }
  }

  int i = 0;
  while (i < player_count)
    {
        double val;
        if (mode == 1)
        {
            val = calc_average(runs[i], times_out[i]);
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
            val = calc_strike_rate(runs[i], balls_faced[i]);
            if (val < 0.0)
            {
                printf("| %-8d | %-18s | %-8d | %-8d | %-15s |\n", ids[i], names[i], runs[i], balls_faced[i], "N/A");
            }
            else
            {
                printf("| %-8d | %-18s | %-8d | %-8d | %-15.2f |\n", ids[i], names[i], runs[i], balls_faced[i], val);
            }
        }
        i = i + 1;
    }
}


void search_player(int ids[], char names[][NAME_LEN], int innings[], int runs[], int times_out[], int balls_faced[], int player_count)
{
    if(player_count == 0)
    {
        printf("No player database.\n");
        return ;
    }
    int search_id = 0;
    int found_index = -1;
    printf("        Search by Player      \n");
    printf("Enter player id to search: ");
    if(scanf("%d", &search_id) != 1)
    {
        printf("Invalid.\n");
        return ;
    }

    find_player(search_id, ids, player_count, &found_index);
    if(found_index != -1)
    {
        double avg = calc_average(runs[found_index], times_out[found_index]);
        double sr = calc_strike_rate(runs[found_index], balls_faced[found_index]);
        display_player_stats(ids[found_index], names[found_index], innings[found_index],runs[found_index], times_out[found_index], balls_faced[found_index], avg, sr);
    }
    else
    {
        printf("Player ID not found.\n");
    }
}


void find_player(int search_id, int ids[], int count, int *found_index)
{
    *found_index = -1;
    int i = 0;
    while (i < count)
    {
        if(ids[i] == search_id)
        {
            *found_index = i;
            break;
        }

        i = i+1;
    }
}

void display_player_stats(int player_id, char name, int innings, int runs, int times_out, int balls_faced, double batting_average, double strike_rate)
{
    print_line();
    printf("| %-8s | %-6s | %-8s | %-6s | %-6s | %-6s | %-10s | %-12s |\n",
           "ID", "Name", "Innings", "Runs", "Outs", "Balls", "Average", "Strike Rate");
    print_line();
    printf("| %-8d | %-6c | %-8d | %-6d | %-6d | %-6d | ",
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
        printf("%-12s |\n", "N/A");
    }
    else
    {
        printf("%-12.2f |\n", strike_rate);
    }
    print_line();
}
