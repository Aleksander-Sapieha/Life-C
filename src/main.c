/*
**  File: Life-C/src/main.c
**
**  Creator: Aleksander Sapieha (sourceguy68@gmail.com)
**
**  Contributors:
**  Aleksander Sapieha (sourceguy68@gmail.com)
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#ifdef _WIN64
#define CLEAR "cls"
#else
#define CLEAR "clear"
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <sys/stat.h>

#ifdef _WIN32
#include <direct.h>
#define MKDIR(path) _mkdir(path)
#else
#define MKDIR(path) mkdir(path, 0755)
#endif

void getSavePath(char *path, size_t size) {
    const char *home;

#ifdef _WIN32
    home = getenv("LOCALAPPDATA");
    if (home == NULL) home = getenv("USERPROFILE");

    snprintf(path, size, "%s\\LifeSim", home);
#else
    home = getenv("XDG_DATA_HOME");

    if (home != NULL && home[0] != '\0') {
        snprintf(path, size, "%s/life-c", home);
    } else {
        home = getenv("HOME");
        snprintf(path, size, "%s/.local/share/life-c", home);
    }
#endif

    MKDIR(path);
}

FILE *sav;

typedef struct {
    char name[100];
    int age;
    int health;
    int happiness;
    int money;
    int social;
    char job[50];
    bool married;
    int children;
    bool ownsHouse;
    bool retired;
} Player;

void clearScreen(void) {
    system(CLEAR);
}

#define SAVE_PATH getSavePath()

Player createPlayer(const char *name) {
    Player p;

    snprintf(p.name, sizeof(p.name), "%s", name);
    p.age = 18;
    p.health = 100;
    p.happiness = 50;
    p.money = 100;
    p.social = 50;
    strcpy(p.job, "Unemployed");
    p.married = false;
    p.children = 0;
    p.ownsHouse = false;
    p.retired = false;

    return p;
}

void showStatus(Player *p) {
    printf("Life: C Edition v1.0.0");
    printf("\n--- Status ---\n");
    printf("Name: %s\n", p->name);
    printf("Age: %d\n", p->age);
    printf("Health: %d\n", p->health);
    printf("Happiness: %d\n", p->happiness);
    printf("Money: $%d\n", p->money);
    printf("Social: %d\n", p->social);
    printf("Job: %s\n", p->job);
    printf("Married: %s\n", p->married ? "Yes" : "No");
    printf("Children: %d\n", p->children);
    printf("Owns House: %s\n", p->ownsHouse ? "Yes" : "No");
    printf("Retired: %s\n", p->retired ? "Yes" : "No");
}

bool isAlive(Player *p) {
    return p->health > 0 && p->happiness > 0;
}

void clampStats(Player *p) {
    if (p->health > 100) p->health = 100;
    if (p->happiness > 100) p->happiness = 100;
    if (p->social > 100) p->social = 100;

    if (p->health < 0) p->health = 0;
    if (p->happiness < 0) p->happiness = 0;
    if (p->social < 0) p->social = 0;
}

void saveGame(Player *player) {
    char directory[1024];
    char path[1100];

    getSavePath(directory, sizeof(directory));

#ifdef _WIN32
    snprintf(path, sizeof(path), "%s\\save.dat", directory);
#else
    snprintf(path, sizeof(path), "%s/save.dat", directory);
#endif

    FILE *file = fopen(path, "wb");

    if (file == NULL) {
        perror("Save failed");
        return;
    }

    fwrite(player, sizeof(Player), 1, file);
    fclose(file);
}

bool loadGame(Player *player) {
    char directory[1024];
    char path[1100];

    getSavePath(directory, sizeof(directory));

#ifdef _WIN32
    snprintf(path, sizeof(path), "%s\\save.dat", directory);
#else
    snprintf(path, sizeof(path), "%s/save.dat", directory);
#endif

    FILE *file = fopen(path, "rb");

    if (file == NULL) {
        return false;
    }

    bool success = fread(player, sizeof(Player), 1, file) == 1;

    fclose(file);

    return success;
}

void randomEvent(Player *p) {
    int event = rand() % 5;

    switch (event) {
        case 0:
            printf("You found a small gift! Money +10, Happiness +5\n");
            p->money += 10;
            p->happiness += 5;
            break;

        case 1:
            printf("You caught a cold. Health -10, Happiness -5\n");
            p->health -= 10;
            p->happiness -= 5;
            break;

        case 2:
            printf("Your friend invited you out. Social +10, Happiness +10, Money -5\n");
            p->social += 10;
            p->happiness += 10;
            p->money -= 5;
            break;

        case 3:
            printf("Unexpected car repair! Money -20, Happiness -5\n");
            p->money -= 20;
            p->happiness -= 5;
            break;

        case 4:
            printf("You exercised and ate healthy today. Health +10, Happiness +5\n");
            p->health += 10;
            p->happiness += 5;
            break;
    }

    clampStats(p);
}

void chooseAction(Player *p) {
    int choice;

    printf("\nWhat do you want to do today?\n");
    printf("1. Work\n");
    printf("2. Relax\n");
    printf("3. Exercise\n");
    printf("4. Socialize\n");
    printf("5. Look for a job\n");
    printf("6. Buy a house\n");
    printf("7. Have a child\n");
    printf("8. Save game\n");

    scanf("%d", &choice);

    switch (choice) {
        case 1:
            clearScreen();

            if (strcmp(p->job, "Unemployed") == 0 ||
                strcmp(p->job, "Retired") == 0) {
                printf("You cannot work.\n");
            } else {
                printf("You worked at your job. Money +50, Happiness -10, Health -5\n");
                p->money += 50;
                p->happiness -= 10;
                p->health -= 5;
            }
            break;

        case 2:
            clearScreen();
            printf("You relaxed. Happiness +15, Health +5\n");
            p->happiness += 15;
            p->health += 5;
            p->social -= 5;
            break;

        case 3:
            clearScreen();
            printf("You exercised. Health +15, Happiness +5\n");
            p->health += 15;
            p->happiness += 5;
            break;

        case 4:
            clearScreen();
            printf("You socialized. Social +20, Happiness +10, Money -10\n");
            p->social += 20;
            p->happiness += 10;
            p->money -= 10;
            break;

        case 5: {
            clearScreen();

            int jobChoice;

            printf("Choose a job:\n");
            printf("1. Engineer (Money +70/day)\n");
            printf("2. Artist (Money +30/day, Happiness +10)\n");
            printf("3. Teacher (Money +40/day, Social +10)\n");

            scanf("%d", &jobChoice);

            switch (jobChoice) {
                case 1:
                    strcpy(p->job, "Engineer");
                    break;

                case 2:
                    strcpy(p->job, "Artist");
                    break;

                case 3:
                    strcpy(p->job, "Teacher");
                    break;

                default:
                    printf("Invalid choice.\n");
                    break;
            }
            break;
        }

        case 6:
            clearScreen();

            if (!p->ownsHouse && p->money >= 100) {
                printf("You bought a house! Money -100, Happiness +20\n");
                p->ownsHouse = true;
                p->money -= 100;
                p->happiness += 20;
            } else if (p->ownsHouse) {
                printf("You already own a house.\n");
            } else {
                printf("Not enough money to buy a house.\n");
            }
            break;

        case 7:
            clearScreen();

            if (p->married) {
                printf("You had a child! Happiness +20, Social +10, Money -20\n");
                p->children++;
                p->happiness += 20;
                p->social += 10;
                p->money -= 20;
            } else {
                printf("You must be married to have a child.\n");
            }
            break;
        
        case 8:
            clearScreen();
            saveGame(p);
            break;

        default:
            clearScreen();
            printf("You did nothing today.\n");
            break;
    }

    clampStats(p);
}

int main(void) {
    char playerName[100];

    Player player;

    if (!loadGame(&player)) {
        printf("No save found. Creating new player!\n");
        printf("Enter your name: ");

        if (scanf("%99s", playerName) != 1) {
            return 1;
        }

        player = createPlayer(playerName);
    }

    srand((unsigned int)time(NULL));

    while (isAlive(&player) && player.age <= 100) {
        showStatus(&player);

        randomEvent(&player);
        chooseAction(&player);

        if (player.age >= 65 && !player.retired) {
            printf("You have reached retirement age. You are now retired.\n");
            player.retired = true;
            strcpy(player.job, "Retired");
        }

        player.age++;
        saveGame(&player);
    }

    printf("\nGame Over! %s lived until age %d.\n",
           player.name, player.age);

    printf("Final Stats: Happiness %d, Health %d, Money $%d, Social %d, Children %d, House %s\n",
           player.happiness,
           player.health,
           player.money,
           player.social,
           player.children,
           player.ownsHouse ? "Yes" : "No");

    return 0;
}
