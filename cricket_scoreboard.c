#include <stdio.h>
#include <string.h>

#define PLAYERS 2

typedef struct {
    char name[30];
    int runs;
    int balls;
} Player;

typedef struct {
    char name[30];
    Player player[PLAYERS];
    int score;
    int wickets;
} Team;

void show(Team *team, int balls) {
    printf("\n%s: %d/%d (%d.%d overs)\n", team->name, team->score,
           team->wickets, balls / 6, balls % 6);
    for (int i = 0; i < PLAYERS; i++)
        printf("%s - %d runs (%d balls)%s\n", team->player[i].name,
               team->player[i].runs, team->player[i].balls,
               team->player[i].runs == -1 ? " OUT" : "");
}

void play_innings(Team *team, int overs, int target) {
    int striker = 0, other = 1, balls = 0, runs, wicket;

    while (balls < overs * 6 && team->wickets < PLAYERS - 1 &&
           (target == 0 || team->score < target)) {
        printf("\n%s batting. Runs (0-6): ", team->player[striker].name);
        scanf("%d", &runs);
        if (runs < 0 || runs > 6) {
            printf("Enter 0 to 6.\n");
            continue;
        }

        printf("Wicket (0=no, 1=yes): ");
        scanf("%d", &wicket);
        if (wicket != 0 && wicket != 1) {
            printf("Enter 0 or 1.\n");
            continue;
        }

        team->score += runs;
        team->player[striker].runs += runs;
        team->player[striker].balls++;
        balls++;

        if (wicket) {
            team->wickets++;
            team->player[striker].runs = -1;
        } else if (runs % 2) {
            int temp = striker;
            striker = other;
            other = temp;
        }
        if (balls % 6 == 0) {
            int temp = striker;
            striker = other;
            other = temp;
        }
        show(team, balls);
    }
}

void demo(void) {
    Team a = {"Tigers", {{"A", 0, 0}, {"B", 0, 0}}, 0, 0};
    Team b = {"Falcons", {{"X", 0, 0}, {"Y", 0, 0}}, 0, 0};
    printf("Demo match\n");
    play_innings(&a, 1, 0);
    play_innings(&b, 1, a.score + 1);
    printf("\nWinner: %s\n", b.score > a.score ? b.name : a.name);
}

int main(int argc, char **argv) {
    Team first = {"Team 1", {{"Player 1", 0, 0}, {"Player 2", 0, 0}}, 0, 0};
    Team second = {"Team 2", {{"Player 1", 0, 0}, {"Player 2", 0, 0}}, 0, 0};
    int overs;

    if (argc == 2 && strcmp(argv[1], "--demo") == 0) {
        demo();
        return 0;
    }

    printf("Simple Cricket Scoreboard\n");
    printf("Overs per innings: ");
    scanf("%d", &overs);
    play_innings(&first, overs, 0);
    play_innings(&second, overs, first.score + 1);
    printf("\nFinal: %s %d, %s %d\n", first.name, first.score,
           second.name, second.score);
    return 0;
}
