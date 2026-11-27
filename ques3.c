#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define N 3

struct Character {
    char name[30];
    char classType;
    int health, attack, defense, speed;
    float powerScore;
};

void printRoster(struct Character *arr, int n) {
    int i;

    printf("\n========== CHARACTER ROSTER ==========\n");
    printf("%-15s %-8s %-5s %-5s %-5s %-5s %-10s\n",
           "Name", "Class", "HP", "ATK", "DEF", "SPD", "Score");

    for (i = 0; i < n; i++) {
        printf("%-15s %-8c %-5d %-5d %-5d %-5d %-10.2f\n",
               arr[i].name, arr[i].classType,
               arr[i].health, arr[i].attack,
               arr[i].defense, arr[i].speed,
               arr[i].powerScore);
    }
}

void printCharacterCard(struct Character *c) {
    printf("\n======= CHARACTER CARD =======\n");
    printf("Name: %s\n", c->name);
    printf("Class: %c\n", c->classType);
    printf("Health: %d\n", c->health);
    printf("Attack: %d\n", c->attack);
    printf("Defense: %d\n", c->defense);
    printf("Speed: %d\n", c->speed);
    printf("Power Score: %.2f\n", c->powerScore);
    printf("==============================\n");
}

int main() {
    struct Character arr[N];
    int i, j, duplicate;
    int warriors = 0, mages = 0, archers = 0;
    int highest = 0;

    for (i = 0; i < N; i++) {

        do {
            duplicate = 0;

            printf("\nEnter character %d name: ", i + 1);
            scanf(" %29[^\n]", arr[i].name);

            for (j = 0; j < i; j++) {
                int k = 0;
                int same = 1;

                while (arr[i].name[k] != '\0' &&
                       arr[j].name[k] != '\0') {

                    if (tolower(arr[i].name[k]) !=
                        tolower(arr[j].name[k])) {
                        same = 0;
                        break;
                    }
                    k++;
                }

                if (same &&
                    arr[i].name[k] == '\0' &&
                    arr[j].name[k] == '\0') {
                    duplicate = 1;
                    printf("Duplicate name! Enter again.\n");
                    break;
                }
            }

        } while (duplicate);

        printf("Enter class (W/M/A): ");
        scanf(" %c", &arr[i].classType);
        arr[i].classType = toupper(arr[i].classType);

        printf("Enter health (100-1000): ");
        scanf("%d", &arr[i].health);

        while (arr[i].health < 100 || arr[i].health > 1000) {
            printf("Invalid! Enter health again: ");
            scanf("%d", &arr[i].health);
        }

        printf("Enter attack (10-100): ");
        scanf("%d", &arr[i].attack);

        while (arr[i].attack < 10 || arr[i].attack > 100) {
            printf("Invalid! Enter attack again: ");
            scanf("%d", &arr[i].attack);
        }

        printf("Enter defense (10-100): ");
        scanf("%d", &arr[i].defense);

        while (arr[i].defense < 10 || arr[i].defense > 100) {
            printf("Invalid! Enter defense again: ");
            scanf("%d", &arr[i].defense);
        }

        printf("Enter speed (10-100): ");
        scanf("%d", &arr[i].speed);

        while (arr[i].speed < 10 || arr[i].speed > 100) {
            printf("Invalid! Enter speed again: ");
            scanf("%d", &arr[i].speed);
        }
    }

    // Calculate power scores
    for (i = 0; i < N; i++) {
        arr[i].powerScore =
            (arr[i].health * 0.3) +
            (arr[i].attack * 0.3) +
            (arr[i].defense * 0.2) +
            (arr[i].speed * 0.2);
    }

    // Find highest score using while loop
    i = 1;
    while (i < N) {
        if (arr[i].powerScore > arr[highest].powerScore)
            highest = i;
        i++;
    }

    printf("\nHighest Power Character: %s\n",
           arr[highest].name);
    printf("Power Score: %.2f\n",
           arr[highest].powerScore);

    // Count character classes
    for (i = 0; i < N; i++) {
        if (arr[i].classType == 'W')
            warriors++;
        else if (arr[i].classType == 'M')
            mages++;
        else if (arr[i].classType == 'A')
            archers++;
    }

    printf("\nWarriors: %d\n", warriors);
    printf("Mages: %d\n", mages);
    printf("Archers: %d\n", archers);

    // Overpowered warning
    for (i = 0; i < N; i++) {
        if (arr[i].powerScore > 700 && arr[i].attack > 80)
            printf("Warning: %s is overpowered!\n", arr[i].name);
    }

    printRoster(arr, N);
    printCharacterCard(&arr[highest]);

    return 0;
}