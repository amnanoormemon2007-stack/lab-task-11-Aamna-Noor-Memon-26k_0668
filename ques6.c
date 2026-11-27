#include <stdio.h>
#include <stdlib.h>

struct Reading {
    int hour;
    int minute;
    float temperature;
};

int main() {
    struct Reading *r = NULL;
    struct Reading *temp;
    int n = 0, choice, i, index;
    int highCount = 0, lowCount = 0;
    int longest = 0, current = 0;
    float highThreshold, lowThreshold;
    float sum = 0, average, range;
    float highest, lowest;
    int highHour, highMinute;
    int lowHour, lowMinute;

    printf("Enter high alert threshold: ");
    scanf("%f", &highThreshold);

    printf("Enter low alert threshold: ");
    scanf("%f", &lowThreshold);

    do {
        printf("\n1. Add Reading\n");
        printf("2. Delete Reading\n");
        printf("3. Display Report\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            struct Reading newReading;

            printf("Enter hour (0-23): ");
            scanf("%d", &newReading.hour);

            printf("Enter minute (0-59): ");
            scanf("%d", &newReading.minute);

            printf("Enter temperature: ");
            scanf("%f", &newReading.temperature);

            if (newReading.hour < 0 || newReading.hour > 23 ||
                newReading.minute < 0 || newReading.minute > 59) {
                printf("Invalid time!\n");
                continue;
            }

            if (n > 0) {
                int newTime = newReading.hour * 60 +
                              newReading.minute;

                int previousTime = r[n - 1].hour * 60 +
                                   r[n - 1].minute;

                if (newTime < previousTime) {
                    printf("Time cannot be earlier than previous reading!\n");
                    continue;
                }
            }

            temp = realloc(r, (n + 1) * sizeof(struct Reading));

            if (temp == NULL) {
                printf("Memory allocation failed!\n");
                break;
            }

            r = temp;
            r[n] = newReading;
            n++;

            printf("Reading added successfully!\n");
        }

        else if (choice == 2) {
            if (n == 0) {
                printf("No readings available!\n");
                continue;
            }

            printf("Enter reading number to delete (1-%d): ", n);
            scanf("%d", &index);

            if (index < 1 || index > n) {
                printf("Invalid reading number!\n");
                continue;
            }

            for (i = index - 1; i < n - 1; i++)
                r[i] = r[i + 1];

            n--;

            if (n == 0) {
                free(r);
                r = NULL;
            }
            else {
                temp = realloc(r, n * sizeof(struct Reading));

                if (temp != NULL)
                    r = temp;
            }

            printf("Reading deleted successfully!\n");
        }

        else if (choice == 3) {
            if (n == 0) {
                printf("No readings available!\n");
                continue;
            }

            highest = lowest = r[0].temperature;

            highHour = lowHour = r[0].hour;
            highMinute = lowMinute = r[0].minute;

            sum = 0;
            highCount = lowCount = 0;
            longest = current = 0;

            printf("\n===== TEMPERATURE REPORT =====\n");

            for (i = 0; i < n; i++) {
                printf("%02d:%02d  %.2f C\n",
                       r[i].hour, r[i].minute,
                       r[i].temperature);

                sum += r[i].temperature;

                if (r[i].temperature > highest) {
                    highest = r[i].temperature;
                    highHour = r[i].hour;
                    highMinute = r[i].minute;
                }

                if (r[i].temperature < lowest) {
                    lowest = r[i].temperature;
                    lowHour = r[i].hour;
                    lowMinute = r[i].minute;
                }

                if (r[i].temperature > highThreshold) {
                    highCount++;
                    current++;

                    if (current > longest)
                        longest = current;
                }
                else {
                    current = 0;
                }

                if (r[i].temperature < lowThreshold)
                    lowCount++;

                if (i > 0 &&
                    (r[i].temperature - r[i - 1].temperature > 5 ||
                     r[i - 1].temperature - r[i].temperature > 5)) {
                    printf("Sudden change detected between readings %d and %d!\n",
                           i, i + 1);
                }
            }

            average = sum / n;
            range = highest - lowest;

            printf("\nHighest: %.2f C at %02d:%02d\n",
                   highest, highHour, highMinute);

            printf("Lowest: %.2f C at %02d:%02d\n",
                   lowest, lowHour, lowMinute);

            printf("High alerts: %d\n", highCount);
            printf("Low alerts: %d\n", lowCount);
            printf("Average temperature: %.2f C\n", average);
            printf("Temperature range: %.2f C\n", range);
            printf("Longest continuous high alert: %d readings\n",
                   longest);
        }

        else if (choice != 4) {
            printf("Invalid choice!\n");
        }

    } while (choice != 4);

    free(r);

    return 0;
}