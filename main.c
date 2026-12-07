#include <time.h>
#include <string.h>
#include "smm_object.h"
#include "smm_database.h"
#include "smm_common.h"

#define BOARDFILEPATH "marbleBoardConfig.txt"
#define FOODFILEPATH "marbleFoodConfig.txt"
#define FESTFILEPATH "marbleFestivalConfig.txt"

static int board_nr, food_nr, festival_nr, player_nr;
static char playerName[MAX_PLAYER][MAX_CHARNAME];
static int position[MAX_PLAYER], energy[MAX_PLAYER];
static int credit[MAX_PLAYER], experimenting[MAX_PLAYER];
static int experimentGoal[MAX_PLAYER];
static int winner = -1;

static int loadConfig(void)
{
    FILE* fp;
    char name[MAX_CHARNAME];
    int type, c, e;
    fp = fopen(BOARDFILEPATH, "r");
    if (!fp) return 0;
    while (fscanf(fp, "%199s %d %d %d", name, &type, &c, &e) == 4) {
        if (type < 0 || type > 6 || smmdb_addTail(LISTNO_NODE, smmObj_genNode(name, type, c, e)) != 0) {
            fclose(fp); return 0;
        }
    }
    fclose(fp);
    board_nr = smmdb_len(LISTNO_NODE);
    fp = fopen(FOODFILEPATH, "r");
    if (!fp) return 0;
    while (fscanf(fp, "%199s %d", name, &e) == 2) {
        if (smmdb_addTail(LISTNO_FOODCARD, smmObj_genFood(name, e)) != 0) { fclose(fp); return 0; }
    }
    fclose(fp);
    food_nr = smmdb_len(LISTNO_FOODCARD);
    fp = fopen(FESTFILEPATH, "r");
    if (!fp) return 0;
    while (fscanf(fp, "%199s", name) == 1) {
        if (smmdb_addTail(LISTNO_FESTCARD, smmObj_genFestival(name)) != 0) { fclose(fp); return 0; }
    }
    fclose(fp);
    festival_nr = smmdb_len(LISTNO_FESTCARD);
    return board_nr > 0 && food_nr > 0 && festival_nr > 0 && smmObj_getType(smmdb_getData(LISTNO_NODE, 0)) == home;
}

static void printPlayerStatus(void)
{
    int i;
    printf("\n=== Player status ===\n");
    for (i = 0; i < player_nr; i++) {
        printf("%s | Location: %s | Energy: %d | Credit: %d | Experiment: %s\n",
               playerName[i], smmObj_getName(smmdb_getData(LISTNO_NODE, position[i])),
               energy[i], credit[i], experimenting[i] ? "Yes" : "No");
    }
}

static void movePlayer(int player, int die)
{
    int step;
    printf("%s rolled %d\n", playerName[player], die);
    printf("Route: %s", smmObj_getName(smmdb_getData(LISTNO_NODE, position[player])));
    for (step = 0; step < die; step++) {
        void* node;
        position[player] = (position[player] + 1) % board_nr;
        node = smmdb_getData(LISTNO_NODE, position[player]);
        printf(" -> %s", smmObj_getName(node));
        if (smmObj_getType(node) == home) {
            energy[player] += smmObj_getEnergy(node);
            if (credit[player] >= GRADUATE_CREDIT) {
                winner = player;
                break;
            }
        }
    }
    printf("\n");
}

static int hasLecture(int player, const char* name)
{
    int list = LISTNO_OFFSET_GRADE + player;
    for (int j = 0; j < smmdb_len(list); j++) {
        if (strcmp(smmObj_getName(smmdb_getData(list, j)), name) == 0) return 1;
    }
    return 0;
}

static void actionNode(int player)
{
    void* node = smmdb_getData(LISTNO_NODE, position[player]);
    int cost = smmObj_getEnergy(node);
    char* name = smmObj_getName(node);
    char answer[200];
    switch (smmObj_getType(node)) {
    case lecture:
        if (hasLecture(player, name)) { puts("Already completed this lecture."); break; }
        if (energy[player] < cost) { puts("Not enough energy."); break; }
        printf("Take %s? (y/n): ", name);
        fflush(stdout);
        if (!fgets(answer, sizeof(answer), stdin) || (answer[0] != 'y' && answer[0] != 'Y')) break;
        {
            int c = smmObj_getCredit(node);
            smmGrade_e grade = (smmGrade_e)(rand() % 9);
            void* record = smmObj_genGrade(name, c, grade);
            if (!record || smmdb_addTail(LISTNO_OFFSET_GRADE + player, record) != 0) {
                free(record); puts("Could not save lecture."); break;
            }
            energy[player] -= cost;
            credit[player] += c;
            printf("Completed: %s | Credit +%d | Grade %s | Energy -%d\n", name, c, smmObj_getGradeName(grade), cost);
        }
        break;
    case restaurant:
        energy[player] += cost;
        printf("Restaurant: energy +%d\n", cost);
        break;
    case laboratory:
        puts("Laboratory visit: no new experiment.");
        break;
    case home:
        puts("Home: energy already restored during movement.");
        break;
    case experiment:
        for (int j = 0; j < board_nr; j++) {
            int k = (position[player] + j) % board_nr;
            void* lab = smmdb_getData(LISTNO_NODE, k);
            if (smmObj_getType(lab) == laboratory) {
                position[player] = k;
                experimenting[player] = 1;
                experimentGoal[player] = rand() % MAX_DIE + 1;
                printf("Forced move: %s -> %s | Experiment goal: %d\n", name, smmObj_getName(lab), experimentGoal[player]);
                return;
            }
        }
        puts("No laboratory on board.");
        break;
    case foodChance:
        {
            void* card = smmdb_getData(LISTNO_FOODCARD, rand() % food_nr);
            int e = smmObj_getEnergy(card);
            energy[player] += e;
            printf("Food card: %s | Energy %+d\n", smmObj_getName(card), e);
        }
        break;
    case festival:
        {
            void* card = smmdb_getData(LISTNO_FESTCARD, rand() % festival_nr);
            printf("Festival mission: %s\nComplete the mission, then press Enter: ", smmObj_getName(card));
            fflush(stdout);
            fgets(answer, sizeof(answer), stdin);
        }
        break;
    }
}

static void playTurn(int player)
{
    int die = rand() % MAX_DIE + 1;
    if (experimenting[player]) {
        void* lab = smmdb_getData(LISTNO_NODE, position[player]);
        int cost = smmObj_getEnergy(lab);
        energy[player] -= cost;
        printf("Experiment: rolled %d, goal %d, energy -%d\n", die, experimentGoal[player], cost);
        if (die >= experimentGoal[player]) {
            experimenting[player] = 0;
            puts("Experiment successful. Movement resumes next turn.");
        } else puts("Experiment failed. Stay in laboratory.");
        return;
    }
    movePlayer(player, die);
    if (winner < 0) actionNode(player);
}

static void printGrades(int player)
{
    int list = LISTNO_OFFSET_GRADE + player;
    printf("\n=== Graduation transcript: %s ===\n", playerName[player]);
    printf("Lecture | Credit | Grade\n");
    for (int j = 0; j < smmdb_len(list); j++) {
        void* record = smmdb_getData(list, j);
        printf("%s | %d | %s\n", smmObj_getName(record),
               smmObj_getCredit(record), smmObj_getGradeName(smmObj_getGrade(record)));
    }
    printf("Total credits: %d\n", credit[player]);
}

int main(void)
{
    int i;
    setvbuf(stdout, NULL, _IONBF, 0);
    srand((unsigned)time(NULL));
    if (!loadConfig()) { printf("Configuration error.\n"); return 1; }
    printf("Board nodes: %d\nFood cards: %d\nFestival cards: %d\n", board_nr, food_nr, festival_nr);
    printf("Number of players (1-10): ");
    if (scanf("%d", &player_nr) != 1 || player_nr < 1 || player_nr > MAX_PLAYER) return 1;
    for (i = 0; i < player_nr; i++) {
        printf("Player %d name: ", i + 1);
        if (scanf("%199s", playerName[i]) != 1) return 1;
        position[i] = 0;
        energy[i] = smmObj_getEnergy(smmdb_getData(LISTNO_NODE, 0));
        credit[i] = experimenting[i] = 0;
    }
    /* Enter rolls; q permits manual exit for testing. */
    while ((i = getchar()) != '\n' && i != EOF) {}
    i = 0;
    for (;;) {
        char command[32];
        printPlayerStatus();
        printf("\n%s's turn. Press Enter to roll, g for grades, or q to quit: ", playerName[i]);
        fflush(stdout);
        if (!fgets(command, sizeof(command), stdin) || command[0] == 'q') break;
        if (command[0] == 'g') { printGrades(i); continue; }
        if (command[0] != '\n') continue;
        playTurn(i);
        if (winner >= 0) break;
        i = (i + 1) % player_nr;
    }
    if (winner >= 0) {
        printf("\nCongratulations! %s graduated!\n", playerName[winner]);
        printGrades(winner);
    } else {
        puts("Game ended without graduation.");
    }
    return 0;
}
