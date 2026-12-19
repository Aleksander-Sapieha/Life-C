/*
**  File: Life-C/src/main.c
**
**  Creator: Aleksander Sapieha (sourceguy68@gmail.com)
**
**  Contributors:
**  Aleksander Sapieha (sourceguy68@gmail.com)
*/

// Custom headers
#include "player.h"
#include "save.h"
#include "utils.h"

// Standard headers and other dependencies
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void clear_terminal() {
    printf("\033[H\033[J");
}

void randomEvent(Player *p) {
    int event = rand() % 5;
    switch (event) {
        case 0:
            puts("\nYou found a small gift! Money +10, Happiness +5");
            p->money += 10;
            p->happiness += 5;
            break;

        case 1:
            puts("\nYou caught a cold. Health -10, Happiness -5");
            p->health -= 10;
            p->happiness -= 5;
            break;

        case 2:
            puts("\nYour friend invited you out. Social +10, Happiness +10, Money -5");
            p->social += 10;
            p->happiness += 10;
            p->money -= 5;
            break;

        case 3:
            puts("\nUnexpected car repair! Money -20, Happiness -5");
            p->money -= 20;
            p->happiness -= 5;
            break;

        case 4:
            puts("\nYou exercised and ate healthy today. Health +10, Happiness +5");
            p->health += 10;
            p->happiness += 5;
            break;
    }

    clampStats(p);
}

void chooseAction(Player *p) {
    char choice;
    puts("\nWhat do you want to do today?");
    puts("1. Work");
    puts("2. Relax");
    puts("3. Exercise");
    puts("4. Socialize");
    puts("5. Look for a job");
    puts("6. Buy a house");
    puts("7. Have a child");
    puts("8. Save game");

    scanf(" %c", &choice);

    switch (choice) {
        case '1':
            clear_terminal();

            if (strcmp(p->job, "Unemployed") == 0 ||
                strcmp(p->job, "Retired") == 0) {
                puts("You cannot work.");
            } else {
                puts("You worked at your job. Money +50, Happiness -10, Health -5");
                p->money += 50;
                p->happiness -= 10;
                p->health -= 5;
            }
            break;

        case '2':
            clear_terminal();
            puts("You relaxed. Happiness +15, Health +5");
            p->happiness += 15;
            p->health += 5;
            p->social -= 5;
            break;

        case '3':
            clear_terminal();
            puts("You exercised. Health +15, Happiness +5");
            p->health += 15;
            p->happiness += 5;
            break;

        case '4':
            clear_terminal();
            puts("You socialized. Social +20, Happiness +10, Money -10");
            p->social += 20;
            p->happiness += 10;
            p->money -= 10;
            break;

        case '5': {
            clear_terminal();

            char jobChoice;

            puts("Choose a job:");
            puts("1. Engineer (Money +70/day)");
            puts("2. Artist (Money +30/day, Happiness +10)");
            puts("3. Teacher (Money +40/day, Social +10)");

            scanf(" %c", &jobChoice);

            switch (jobChoice) {
                case '1':
                    strcpy(p->job, "Engineer");
                    break;

                case '2':
                    strcpy(p->job, "Artist");
                    break;

                case '3':
                    strcpy(p->job, "Teacher");
                    break;

                default:
                    puts("Invalid choice.");
                    break;
            }
            break;
        }

        case '6':
            clear_terminal();

            if (!p->ownsHouse && p->money >= 100) {
                puts("You bought a house! Money -100, Happiness +20");
                p->ownsHouse = true;
                p->money -= 100;
                p->happiness += 20;
            } else if (p->ownsHouse) {
                puts("You already own a house.");
            } else {
                puts("Not enough money to buy a house.");
            }
            break;

        case '7':
            clear_terminal();

            if (p->married) {
                puts("You had a child! Happiness +20, Social +10, Money -20");
                p->children++;
                p->happiness += 20;
                p->social += 10;
                p->money -= 20;
            } else {
                puts("You must be married to have a child.");
            }
            break;
        
        case '8':
            clear_terminal();
            saveGame(p);
            break;

        default:
            clear_terminal();
            puts("You did nothing today.");
            break;
    }

    clampStats(p);
}

int main(int argc, char **argv) {
    char *playerName;

    Player player;

    if (!loadGame(&player) || !isAlive(&player) || player.age > 100) {
        puts("No save found.");
        puts("Creating new player!");
        if (argc > 1) {
            playerName = strdup(argv[1]);
        } else {

            scanf("%ms", &playerName);
        }

        player = createPlayer(playerName);
        saveGame(&player);
    }

    srand((unsigned int)time(NULL));

    while (isAlive(&player) && player.age <= 100) {
        showStatus(&player);
        puts("");
        randomEvent(&player);
        chooseAction(&player);

        if (player.age >= 65 && !player.retired) {
            puts("You have reached retirement age. You are now retired.");
            player.retired = true;
            strcpy(player.job, "Retired");
        }

        player.age++;

        if (isAlive(&player) && player.age <= 100) {
            saveGame(&player);
        }
    }

    deleteSave();
    puts("\nGame Over! ");
    printf("You lived until age %d.\n", player.age);

    puts("Final Stats: ");
    printf("Happiness: %d\n", player.happiness);
    printf("Health: %d\n", player.health);
    printf("Money: %d\n", player.money);
    printf("Social: %d\n", player.social);
    printf("Children: %d\n", player.children);
    printf("House: %s\n", player.ownsHouse ? "Yes" : "No");
    return 0;
}
