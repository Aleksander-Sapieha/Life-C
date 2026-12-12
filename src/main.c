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
#include <sourceguy/print.h>
#include <sourceguy/terminal.h>
#include <sourceguy/input.h>



void randomEvent(Player *p) {
    int event = rand() % 5;
    switch (event) {
        case 0:
            set_color(TERMINAL_COLOR_GREEN);
            lnprintln("You found a small gift! Money +10, Happiness +5");
            set_color(TERMINAL_COLOR_DEFAULT);
            p->money += 10;
            p->happiness += 5;
            break;

        case 1:
            set_color(TERMINAL_COLOR_RED);
            lnprintln("You caught a cold. Health -10, Happiness -5");
            set_color(TERMINAL_COLOR_DEFAULT);
            p->health -= 10;
            p->happiness -= 5;
            break;

        case 2:
            set_color(TERMINAL_COLOR_GREEN);
            lnprintln("Your friend invited you out. Social +10, Happiness +10, Money -5");
            set_color(TERMINAL_COLOR_DEFAULT);
            p->social += 10;
            p->happiness += 10;
            p->money -= 5;
            break;

        case 3:
            set_color(TERMINAL_COLOR_RED);
            lnprintln("Unexpected car repair! Money -20, Happiness -5");
            set_color(TERMINAL_COLOR_DEFAULT);
            p->money -= 20;
            p->happiness -= 5;
            break;

        case 4:
            set_color(TERMINAL_COLOR_GREEN);
            lnprintln("You exercised and ate healthy today. Health +10, Happiness +5");
            set_color(TERMINAL_COLOR_DEFAULT);
            p->health += 10;
            p->happiness += 5;
            break;
    }

    clampStats(p);
}

void chooseAction(Player *p) {
    char choice;
    lnprintln("What do you want to do today?");
    println("1. Work");
    println("2. Relax");
    println("3. Exercise");
    println("4. Socialize");
    println("5. Look for a job");
    println("6. Buy a house");
    println("7. Have a child");
    println("8. Save game");

    choice = *get_input("> ");

    switch (choice) {
        case '1':
            clear_terminal();

            if (strcmp(p->job, "Unemployed") == 0 ||
                strcmp(p->job, "Retired") == 0) {
                set_color(TERMINAL_COLOR_RED);
                println("You cannot work.");
                set_color(TERMINAL_COLOR_DEFAULT);
            } else {
                set_color(TERMINAL_COLOR_GREEN);
                println("You worked at your job. Money +50, Happiness -10, Health -5");
                p->money += 50;
                p->happiness -= 10;
                p->health -= 5;
                set_color(TERMINAL_COLOR_DEFAULT);
            }
            break;

        case '2':
            clear_terminal();
            set_color(TERMINAL_COLOR_GREEN);
            println("You relaxed. Happiness +15, Health +5");
            p->happiness += 15;
            p->health += 5;
            p->social -= 5;
            set_color(TERMINAL_COLOR_DEFAULT);
            break;

        case '3':
            clear_terminal();
            set_color(TERMINAL_COLOR_GREEN);
            println("You exercised. Health +15, Happiness +5");
            p->health += 15;
            p->happiness += 5;
            set_color(TERMINAL_COLOR_DEFAULT);
            break;

        case '4':
            clear_terminal();
            set_color(TERMINAL_COLOR_GREEN);
            println("You socialized. Social +20, Happiness +10, Money -10");
            p->social += 20;
            p->happiness += 10;
            p->money -= 10;
            set_color(TERMINAL_COLOR_DEFAULT);
            break;

        case '5': {
            clear_terminal();

            char jobChoice;

            println("Choose a job:");
            println("1. Engineer (Money +70/day)");
            println("2. Artist (Money +30/day, Happiness +10)");
            println("3. Teacher (Money +40/day, Social +10)");

            jobChoice = *get_input("> ");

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
                    println("Invalid choice.");
                    break;
            }
            break;
        }

        case '6':
            clear_terminal();

            if (!p->ownsHouse && p->money >= 100) {
                set_color(TERMINAL_COLOR_GREEN);
                println("You bought a house! Money -100, Happiness +20");
                p->ownsHouse = true;
                p->money -= 100;
                p->happiness += 20;
                set_color(TERMINAL_COLOR_DEFAULT);
            } else if (p->ownsHouse) {
                set_color(TERMINAL_COLOR_RED);
                println("You already own a house.");
                set_color(TERMINAL_COLOR_DEFAULT);
            } else {
                set_color(TERMINAL_COLOR_RED);
                println("Not enough money to buy a house.");
                set_color(TERMINAL_COLOR_DEFAULT);
            }
            break;

        case '7':
            clear_terminal();

            if (p->married) {
                set_color(TERMINAL_COLOR_GREEN);
                println("You had a child! Happiness +20, Social +10, Money -20");
                p->children++;
                p->happiness += 20;
                p->social += 10;
                p->money -= 20;
                set_color(TERMINAL_COLOR_DEFAULT);
            } else {
                set_color(TERMINAL_COLOR_RED);
                println("You must be married to have a child.");
                set_color(TERMINAL_COLOR_DEFAULT);
            }
            break;
        
        case '8':
            clear_terminal();
            saveGame(p);
            break;

        default:
            clear_terminal();
            println("You did nothing today.");
            break;
    }

    clampStats(p);
}

int main(int argc, char **argv) {
    char *playerName;

    Player player;

    if (!loadGame(&player) || !isAlive(&player) || player.age > 100) {
        set_color(TERMINAL_COLOR_RED);
        println("No save found.");
        set_color(TERMINAL_COLOR_DEFAULT);
        println("Creating new player!");
        if (argc > 1) {
            snprintf(playerName, sizeof(playerName), "%s", argv[1]);
        } else {

            playerName = get_input("Enter your name: ");
        }

        player = createPlayer(playerName);
        saveGame(&player);
    }

    srand((unsigned int)time(NULL));

    while (isAlive(&player) && player.age <= 100) {
        showStatus(&player);
        println("");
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
    set_color(TERMINAL_COLOR_RED);
    println("\nGame Over! ");
    set_color(TERMINAL_COLOR_DEFAULT);
    println("You lived until age ", player.age, ".");

    println("Final Stats: ");
    println("Happiness: ", player.happiness);
    println("Health: ", player.health);
    println("Money: ", player.money);
    println("Social: ", player.social);
    println("Children: ", player.children);
    println("House: ", player.ownsHouse ? "Yes" : "No");
    return 0;
}
