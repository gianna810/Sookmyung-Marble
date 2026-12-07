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
        }
    }
    printf("\n");
}

int main(void)
{
    int i;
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
    /* Temporary movement test: Enter rolls, q ends the test. */
    while ((i = getchar()) != '\n' && i != EOF) {}
    i = 0;
    for (;;) {
        char command[32];
        printPlayerStatus();
        printf("\n%s's turn. Press Enter to roll or q to quit: ", playerName[i]);
        fflush(stdout);
        if (!fgets(command, sizeof(command), stdin) || command[0] == 'q') break;
        if (command[0] != '\n') continue;
        movePlayer(i, rand() % MAX_DIE + 1);
        i = (i + 1) % player_nr;
    }
    printf("Movement test finished.\n");
    return 0;
}
