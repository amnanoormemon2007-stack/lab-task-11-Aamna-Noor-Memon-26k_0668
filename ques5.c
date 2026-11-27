#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Seat {
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
};

int isValidRoll(const char *roll) {
    int len = strlen(roll);
    int i;

    if (len < 6 || len > 12)
        return 0;

    for (i = 0; roll[i] != '\0'; i++) {
        if (!isalnum((unsigned char)roll[i]))
            return 0;
    }

    return 1;
}

int compareRoll(const char *a, const char *b) {
    int i = 0;

    while (a[i] && b[i]) {
        if (tolower((unsigned char)a[i]) !=
            tolower((unsigned char)b[i]))
            return 0;
        i++;
    }

    return a[i] == '\0' && b[i] == '\0';
}

void generateSeats(struct Seat *s, int n, int capacity) {
    int i;

    for (i = 0; i < n; i++) {
        s[i].hallNumber = (i / capacity) + 1;

        sprintf(s[i].seatNumber, "H%d-S%02d",
                s[i].hallNumber, (i % capacity) + 1);
    }
}

int main() {
    struct Seat *students = NULL;
    struct Seat temp;
    int n = 0, capacity, choice, i, j;
    int found, duplicate, removeIndex;
    char name[100], roll[15], search[15];

    printf("Enter hall capacity: ");
    scanf("%d", &capacity);

    if (capacity <= 0) {
        printf("Invalid capacity!\n");
        return 1;
    }

    do {
        printf("\n1. Add Student\n");
        printf("2. Remove Student\n");
        printf("3. Search Student\n");
        printf("4. Display Seating Plan\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter student name: ");
            scanf(" %99[^\n]", name);

            printf("Enter roll number: ");
            scanf("%14s", roll);

            if (!isValidRoll(roll)) {
                printf("Invalid roll number!\n");
                continue;
            }

            duplicate = 0;

            for (i = 0; i < n; i++) {
                if (compareRoll(students[i].rollNumber, roll)) {
                    duplicate = 1;
                    break;
                }
            }

            if (duplicate) {
                printf("Duplicate roll number!\n");
                continue;
            }

            students = realloc(students,
                               (n + 1) * sizeof(struct Seat));

            if (students == NULL) {
                printf("Memory allocation failed!\n");
                return 1;
            }

            students[n].studentName =
                malloc(strlen(name) + 1);

            if (students[n].studentName == NULL) {
                printf("Memory allocation failed!\n");
                free(students);
                return 1;
            }

            strcpy(students[n].studentName, name);
            strcpy(students[n].rollNumber, roll);

            n++;

            generateSeats(students, n, capacity);

            printf("Student added successfully!\n");
        }

        else if (choice == 2) {
            printf("Enter roll number to remove: ");
            scanf("%14s", search);

            removeIndex = -1;

            for (i = 0; i < n; i++) {
                if (compareRoll(students[i].rollNumber, search)) {
                    removeIndex = i;
                    break;
                }
            }

            if (removeIndex == -1) {
                printf("Student not found!\n");
            }
            else {
                free(students[removeIndex].studentName);

                for (i = removeIndex; i < n - 1; i++)
                    students[i] = students[i + 1];

                n--;

                if (n == 0) {
                    free(students);
                    students = NULL;
                }
                else {
                    struct Seat *tempPtr =
                        realloc(students, n * sizeof(struct Seat));

                    if (tempPtr != NULL)
                        students = tempPtr;
                }

                generateSeats(students, n, capacity);

                printf("Student removed successfully!\n");
            }
        }

        else if (choice == 3) {
            printf("Enter roll number to search: ");
            scanf("%14s", search);

            found = 0;

            for (i = 0; i < n; i++) {
                if (compareRoll(students[i].rollNumber, search)) {
                    printf("\nStudent: %s\n",
                           students[i].studentName);
                    printf("Seat: %s\n",
                           students[i].seatNumber);
                    printf("Hall: %d\n",
                           students[i].hallNumber);
                    found = 1;
                    break;
                }
            }

            if (!found)
                printf("Student not found!\n");
        }

        else if (choice == 4) {
            // Sort alphabetically by roll number
            for (i = 0; i < n - 1; i++) {
                for (j = 0; j < n - i - 1; j++) {
                    if (strcasecmp(students[j].rollNumber,
                                   students[j + 1].rollNumber) > 0) {
                        temp = students[j];
                        students[j] = students[j + 1];
                        students[j + 1] = temp;
                    }
                }
            }

            generateSeats(students, n, capacity);

            printf("\n===== FINAL SEATING PLAN =====\n");

            for (i = 0; i < n; i++) {
                printf("\nHall: %d\n", students[i].hallNumber);
                printf("Name: %s\n", students[i].studentName);
                printf("Roll: %s\n", students[i].rollNumber);
                printf("Seat: %s\n", students[i].seatNumber);
            }
        }

        else if (choice != 5) {
            printf("Invalid choice!\n");
        }

    } while (choice != 5);

    for (i = 0; i < n; i++)
        free(students[i].studentName);

    free(students);

    printf("Memory released. Program ended.\n");

    return 0;
}