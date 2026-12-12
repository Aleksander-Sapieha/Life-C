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

// Standard headers
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sourceguy/print.h>



void randomEvent(Player *p) {
    int event = rand() % 5;

    switch (event) {
        case 0:
            println("You found a small gift! Money +10, Happiness +5");
            p->money += 10;
            p->happiness += 5;
            break;

        case 1:
            println("You caught a cold. Health -10, Happiness -5");
            p->health -= 10;
            p->happiness -= 5;
            break;

        case 2:
            println("Your friend invited you out. Social +10, Happiness +10, Money -5");
            p->social += 10;
            p->happiness += 10;
            p->money -= 5;
            break;

        case 3:
            println("Unexpected car repair! Money -20, Happiness -5");
            p->money -= 20;
            p->happiness -= 5;
            break;

        case 4:
            println("You exercised and ate healthy today. Health +10, Happiness +5");
            p->health += 10;
            p->happiness += 5;
            break;
    }

    clampStats(p);
}

void chooseAction(Player *p) {
    int choice;

    lnprintln("What do you want to do today?");
    println("1. Work");
    println("2. Relax");
    println("3. Exercise");
    println("4. Socialize");
    println("5. Look for a job");
    println("6. Buy a house");
    println("7. Have a child");
    println("8. Save game");

    scanf("%d", &choice);

    switch (choice) {
        case 1:
            clearScreen();

            if (strcmp(p->job, "Unemployed") == 0 ||
                strcmp(p->job, "Retired") == 0) {
                println("You cannot work.");
            } else {
                println("You worked at your job. Money +50, Happiness -10, Health -5");
                p->money += 50;
                p->happiness -= 10;
                p->health -= 5;
            }
            break;

        case 2:
            clearScreen();
            println("You relaxed. Happiness +15, Health +5");
            p->happiness += 15;
            p->health += 5;
            p->social -= 5;
            break;

        case 3:
            clearScreen();
            println("You exercised. Health +15, Happiness +5");
            p->health += 15;
            p->happiness += 5;
            break;

        case 4:
            clearScreen();
            println("You socialized. Social +20, Happiness +10, Money -10");
            p->social += 20;
            p->happiness += 10;
            p->money -= 10;
            break;

        case 5: {
            clearScreen();

            int jobChoice;

            println("Choose a job:");
            println("1. Engineer (Money +70/day)");
            println("2. Artist (Money +30/day, Happiness +10)");
            println("3. Teacher (Money +40/day, Social +10)");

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
                    println("Invalid choice.");
                    break;
            }
            break;
        }

        case 6:
            clearScreen();

            if (!p->ownsHouse && p->money >= 100) {
                println("You bought a house! Money -100, Happiness +20");
                p->ownsHouse = true;
                p->money -= 100;
                p->happiness += 20;
            } else if (p->ownsHouse) {
                println("You already own a house.");
            } else {
                println("Not enough money to buy a house.");
            }
            break;

        case 7:
            clearScreen();

            if (p->married) {
                println("You had a child! Happiness +20, Social +10, Money -20");
                p->children++;
                p->happiness += 20;
                p->social += 10;
                p->money -= 20;
            } else {
                println("You must be married to have a child.");
            }
            break;
        
        case 8:
            clearScreen();
            saveGame(p);
            break;

        default:
            clearScreen();
            println("You did nothing today.");
            break;
    }

    clampStats(p);
}

int main(int argc, char **argv) {
    char playerName[100];

    Player player;

    if (!loadGame(&player) || !isAlive(&player) || player.age > 100) {
        println("No save found. Creating new player!");
        if (argc > 1) {
            snprintf(playerName, sizeof(playerName), "%s", argv[1]);
        } else {
            print("Enter your name: ");

            if (scanf("%99s", playerName) != 1) {
                return 1;
            }
        }

        player = createPlayer(playerName);
        saveGame(&player);
    }

    srand((unsigned int)time(NULL));

    while (isAlive(&player) && player.age <= 100) {
        showStatus(&player);

        randomEvent(&player);
        chooseAction(&player);

        if (player.age >= 65 && !player.retired) {
            println("You have reached retirement age. You are now retired.");
            player.retired = true;
            strcpy(player.job, "Retired");
        }

        player.age++;

        if (isAlive(&player) && player.age <= 100) {
            saveGame(&player);
        }
    }

    deleteSave();

    println("\nGame Over! ", player.name, " lived until age ", player.age, ".");
    println("You lived until age ", player.age, ".");

    println("Final Stats: Happiness: ", player.happiness);
    println("Health: ", player.health);
    println("Money: ", player.money);
    println("Social: ", player.social);
    println("Children: ", player.children);
    println("House: ", player.ownsHouse ? "Yes" : "No");
    return 0;
}
