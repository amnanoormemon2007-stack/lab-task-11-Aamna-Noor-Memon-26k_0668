#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Date {
    int month;
    int year;
};

struct Medicine {
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    struct Date expiry;
};

int compareName(char a[], char b[]) {
    int i = 0;

    while (a[i] && b[i]) {
        if (tolower((unsigned char)a[i]) !=
            tolower((unsigned char)b[i]))
            return 0;

        i++;
    }

    return a[i] == '\0' && b[i] == '\0';
}

int main() {
    struct Medicine *m = NULL;
    struct Medicine *temp;

    int n = 0, choice, i, j;
    int quantity, index;
    int currentMonth, currentYear;
    int found, duplicate;
    float totalValue, highestValue;
    float bill;

    do {
        printf("\n===== MEDICATION INVENTORY =====\n");
        printf("1. Add Medicine\n");
        printf("2. Remove Medicine\n");
        printf("3. Sell Medicine\n");
        printf("4. Restock Medicine\n");
        printf("5. Search Medicine\n");
        printf("6. Expiry Report\n");
        printf("7. Display Inventory\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            struct Medicine newMedicine;

            printf("Enter medicine name: ");
            scanf(" %39[^\n]", newMedicine.medicineName);

            duplicate = 0;

            for (i = 0; i < n; i++) {
                if (compareName(m[i].medicineName,
                                newMedicine.medicineName)) {
                    duplicate = 1;
                    break;
                }
            }

            if (duplicate) {
                printf("Medicine already exists!\n");
                continue;
            }

            printf("Enter quantity: ");
            scanf("%d", &newMedicine.quantityAvailable);

            printf("Enter unit price: ");
            scanf("%f", &newMedicine.unitPrice);

            printf("Enter reorder level: ");
            scanf("%d", &newMedicine.reorderLevel);

            printf("Enter expiry month and year: ");
            scanf("%d %d",
                  &newMedicine.expiry.month,
                  &newMedicine.expiry.year);

            if (newMedicine.quantityAvailable < 0 ||
                newMedicine.unitPrice < 0 ||
                newMedicine.reorderLevel < 0 ||
                newMedicine.expiry.month < 1 ||
                newMedicine.expiry.month > 12 ||
                newMedicine.expiry.year < 1) {
                printf("Invalid medicine details!\n");
                continue;
            }

            temp = realloc(m, (n + 1) * sizeof(struct Medicine));

            if (temp == NULL) {
                printf("Memory allocation failed!\n");
                break;
            }

            m = temp;
            m[n] = newMedicine;
            n++;

            printf("Medicine added successfully!\n");
        }

        else if (choice == 2) {
            char name[40];

            printf("Enter medicine name to remove: ");
            scanf(" %39[^\n]", name);

            index = -1;

            for (i = 0; i < n; i++) {
                if (compareName(m[i].medicineName, name)) {
                    index = i;
                    break;
                }
            }

            if (index == -1) {
                printf("Medicine not found!\n");
            }
            else {
                for (i = index; i < n - 1; i++)
                    m[i] = m[i + 1];

                n--;

                if (n == 0) {
                    free(m);
                    m = NULL;
                }
                else {
                    temp = realloc(m, n * sizeof(struct Medicine));

                    if (temp != NULL)
                        m = temp;
                }

                printf("Medicine removed successfully!\n");
            }
        }

        else if (choice == 3) {
            char name[40];

            printf("Enter medicine name: ");
            scanf(" %39[^\n]", name);

            found = 0;

            for (i = 0; i < n; i++) {
                if (compareName(m[i].medicineName, name)) {
                    found = 1;

                    printf("Enter quantity to sell: ");
                    scanf("%d", &quantity);

                    if (quantity <= 0 ||
                        quantity > m[i].quantityAvailable) {
                        printf("Invalid quantity or insufficient stock!\n");
                    }
                    else {
                        bill = quantity * m[i].unitPrice;

                        m[i].quantityAvailable -= quantity;

                        printf("Sale successful!\n");
                        printf("Bill Amount: Rs. %.2f\n", bill);
                    }

                    break;
                }
            }

            if (!found)
                printf("Medicine not found!\n");
        }

        else if (choice == 4) {
            char name[40];

            printf("Enter medicine name: ");
            scanf(" %39[^\n]", name);

            found = 0;

            for (i = 0; i < n; i++) {
                if (compareName(m[i].medicineName, name)) {
                    printf("Enter quantity to restock: ");
                    scanf("%d", &quantity);

                    if (quantity <= 0) {
                        printf("Invalid quantity!\n");
                    }
                    else {
                        m[i].quantityAvailable += quantity;
                        printf("Restock successful!\n");
                    }

                    found = 1;
                    break;
                }
            }

            if (!found)
                printf("Medicine not found!\n");
        }

        else if (choice == 5) {
            char name[40];

            printf("Enter medicine name to search: ");
            scanf(" %39[^\n]", name);

            found = 0;

            for (i = 0; i < n; i++) {
                if (compareName(m[i].medicineName, name)) {
                    printf("\nName: %s\n", m[i].medicineName);
                    printf("Quantity: %d\n",
                           m[i].quantityAvailable);
                    printf("Unit Price: Rs. %.2f\n",
                           m[i].unitPrice);
                    printf("Reorder Level: %d\n",
                           m[i].reorderLevel);
                    printf("Expiry: %02d/%d\n",
                           m[i].expiry.month,
                           m[i].expiry.year);

                    found = 1;
                    break;
                }
            }

            if (!found)
                printf("Medicine not found!\n");
        }

        else if (choice == 6) {
            printf("Enter current month and year: ");
            scanf("%d %d", &currentMonth, &currentYear);

            if (currentMonth < 1 || currentMonth > 12 ||
                currentYear < 1) {
                printf("Invalid current date!\n");
                continue;
            }

            printf("\n===== EXPIRY REPORT =====\n");

            for (i = 0; i < n; i++) {
                int current = currentYear * 12 + currentMonth;
                int expiry = m[i].expiry.year * 12 +
                             m[i].expiry.month;

                if (expiry < current) {
                    printf("%s: EXPIRED\n", m[i].medicineName);
                }
                else if (expiry <= current + 3) {
                    printf("%s: Expiring within 3 months\n",
                           m[i].medicineName);
                }
            }
        }

        else if (choice == 7|| choice==8) {
            totalValue = 0;
            highestValue = -1;
            index = -1;

            printf("\n===== COMPLETE INVENTORY =====\n");

            for (i = 0; i < n; i++) {
                float stockValue =
                    m[i].quantityAvailable * m[i].unitPrice;

                totalValue += stockValue;

                if (stockValue > highestValue) {
                    highestValue = stockValue;
                    index = i;
                }

                printf("\nMedicine: %s\n", m[i].medicineName);
                printf("Quantity: %d\n", m[i].quantityAvailable);
                printf("Price: Rs. %.2f\n", m[i].unitPrice);
                printf("Stock Value: Rs. %.2f\n", stockValue);
                printf("Expiry: %02d/%d\n",
                       m[i].expiry.month, m[i].expiry.year);

                if (m[i].quantityAvailable < m[i].reorderLevel)
                    printf("WARNING: Low Stock!\n");
            }

            printf("\nTotal Inventory Value: Rs. %.2f\n",
                   totalValue);

            if (index != -1) {
                printf("Highest Stock Value Medicine: %s\n",
                       m[index].medicineName);

                printf("Stock Value: Rs. %.2f\n", highestValue);
            }
        }

        else if (choice != 8) {
            printf("Invalid choice!\n");
        }

    } while (choice != 8);

    // Release dynamically allocated memory
    free(m);

    printf("Inventory memory released.\n");

    return 0;
}