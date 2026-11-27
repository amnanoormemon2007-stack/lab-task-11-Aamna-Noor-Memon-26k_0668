#include <stdio.h>
#include <stdlib.h>

struct Gate {
    int gateID;
    int entries;
    int exits;
    int isOpen;
};

int main() {
    struct Gate *gates;
    int n, capacity, choice;
    int i, id, amount;
    int totalEntries, totalExits, inside;
    int maxAttendance;

    printf("Enter maximum venue capacity: ");
    scanf("%d", &capacity);

    printf("Enter initial number of gates: ");
    scanf("%d", &n);

    gates = malloc(n * sizeof(struct Gate));

    if (gates == NULL) {
        printf("Memory allocation failed!");
        return 1;
    }

    for (i = 0; i < n; i++) {
        gates[i].gateID = i + 1;
        gates[i].entries = 0;
        gates[i].exits = 0;
        gates[i].isOpen = 1;
    }

    do {
        printf("\n===== EVENT ATTENDANCE SYSTEM =====\n");
        printf("1. Record Entries\n");
        printf("2. Record Exits\n");
        printf("3. Add New Gate\n");
        printf("4. Display Summary\n");
        printf("5. Highest Attendance Gate\n");
        printf("6. Attendance Percentage\n");
        printf("7. Close Gate\n");
        printf("8. Display Sorted Gates\n");
        printf("9. Display All Gates\n");
        printf("10. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        totalEntries = 0;
        totalExits = 0;

        for (i = 0; i < n; i++) {
            totalEntries += gates[i].entries;
            totalExits += gates[i].exits;
        }

        inside = totalEntries - totalExits;

        switch (choice) {

        case 1:
            printf("Enter gate ID: ");
            scanf("%d", &id);

            if (id < 1 || id > n || !gates[id-1].isOpen) {
                printf("Invalid or closed gate!\n");
                break;
            }

            printf("Enter number of entries: ");
            scanf("%d", &amount);

            if (amount <= 0) {
                printf("Invalid entry amount!\n");
            }
            else if (inside + amount > capacity) {
                printf("Maximum capacity exceeded!\n");
            }
            else {
                gates[id-1].entries += amount;
                inside += amount;
                printf("Entries recorded successfully!\n");

                if (inside >= capacity * 0.90) {
                    printf("WARNING: Venue reached 90%% capacity!\n");
                }
            }
            break;

        case 2:
            printf("Enter gate ID: ");
            scanf("%d", &id);

            if (id < 1 || id > n) {
                printf("Invalid gate!\n");
                break;
            }

            printf("Enter number of exits: ");
            scanf("%d", &amount);

            if (amount <= 0 || amount > gates[id-1].entries - gates[id-1].exits) {
                printf("Invalid exit amount!\n");
            }
            else {
                gates[id-1].exits += amount;
                printf("Exits recorded successfully!\n");
            }
            break;

        case 3:
            gates = realloc(gates, (n + 1) * sizeof(struct Gate));

            if (gates == NULL) {
                printf("Memory allocation failed!\n");
                return 1;
            }

            n++;
            gates[n-1].gateID = n;
            gates[n-1].entries = 0;
            gates[n-1].exits = 0;
            gates[n-1].isOpen = 1;

            printf("New gate added successfully! Gate ID: %d\n", n);
            break;

        case 4:
            printf("\n===== ATTENDANCE SUMMARY =====\n");
            printf("Total Entries: %d\n", totalEntries);
            printf("Total Exits: %d\n", totalExits);
            printf("People Currently Inside: %d\n", inside);
            printf("Maximum Capacity: %d\n", capacity);
            break;

        case 5:
            if (n > 0) {
                maxAttendance = 0;

                for (i = 1; i < n; i++) {
                    if (gates[i].entries > gates[maxAttendance].entries) {
                        maxAttendance = i;
                    }
                }

                printf("Highest Attendance: Gate %d\n",
                       gates[maxAttendance].gateID);
                printf("Attendance: %d\n",
                       gates[maxAttendance].entries);
            }
            break;

        case 6:
            printf("\n===== ATTENDANCE PERCENTAGE =====\n");

            for (i = 0; i < n; i++) {
                if (totalEntries > 0) {
                    printf("Gate %d: %.2f%%\n",
                           gates[i].gateID,
                           (gates[i].entries * 100.0) / totalEntries);
                }
                else {
                    printf("Gate %d: 0.00%%\n", gates[i].gateID);
                }
            }
            break;

        case 7:
            printf("Enter gate ID to close: ");
            scanf("%d", &id);

            if (id < 1 || id > n) {
                printf("Invalid gate!\n");
            }
            else {
                gates[id-1].isOpen = 0;
                printf("Gate %d closed successfully!\n", id);
            }
            break;

        case 8:
            {
                struct Gate *temp = malloc(n * sizeof(struct Gate));

                if (temp == NULL) {
                    printf("Memory allocation failed!\n");
                    break;
                }

                for (i = 0; i < n; i++) {
                    temp[i] = gates[i];
                }

                for (i = 0; i < n - 1; i++) {
                    for (int j = 0; j < n - i - 1; j++) {
                        if (temp[j].entries < temp[j+1].entries) {
                            struct Gate t = temp[j];
                            temp[j] = temp[j+1];
                            temp[j+1] = t;
                        }
                    }
                }

                printf("\n===== SORTED GATES =====\n");

                for (i = 0; i < n; i++) {
                    printf("Gate %d: %d entries\n",
                           temp[i].gateID, temp[i].entries);
                }

                free(temp);
            }
            break;

        case 9:
            printf("\n===== ALL GATES =====\n");

            for (i = 0; i < n; i++) {
                printf("Gate %d | Entries: %d | Exits: %d | Status: %s\n",
                       gates[i].gateID,
                       gates[i].entries,
                       gates[i].exits,
                       gates[i].isOpen ? "Open" : "Closed");
            }
            break;

        case 10:
            printf("Exiting Attendance System...\n");
            break;

        default:
            printf("Invalid choice!\n");
        }

    } while (choice != 10);

    free(gates);

    return 0;
}