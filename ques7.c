#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Date {
    int day, month, year;
};

struct Checkout {
    char bookTitle[60];
    char memberID[10];
    struct Date checkoutTime;
    int returnDueDays;
    struct Date dueDate;
};

int leapYear(int year) {
    return (year % 400 == 0 ||
           (year % 4 == 0 && year % 100 != 0));
}

int daysInMonth(int month, int year) {
    int days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};

    if (month == 2 && leapYear(year))
        return 29;

    return days[month];
}

void calculateDueDate(struct Checkout *c) {
    int i;

    c->dueDate = c->checkoutTime;

    for (i = 0; i < c->returnDueDays; i++) {
        c->dueDate.day++;

        if (c->dueDate.day > daysInMonth(
            c->dueDate.month, c->dueDate.year)) {

            c->dueDate.day = 1;
            c->dueDate.month++;

            if (c->dueDate.month > 12) {
                c->dueDate.month = 1;
                c->dueDate.year++;
            }
        }
    }
}

int compareDate(struct Date a, struct Date b) {
    if (a.year != b.year)
        return a.year - b.year;

    if (a.month != b.month)
        return a.month - b.month;

    return a.day - b.day;
}

int main() {
    struct Checkout *books = NULL;
    struct Checkout *temp;
    int n = 0, choice, i, count;
    int index, lateDays;
    struct Date today;
    char member[10];
    char title[60];

    do {
        printf("\n===== DIGITAL LIBRARY =====\n");
        printf("1. Add Checkout\n");
        printf("2. Return Book\n");
        printf("3. Overdue Books\n");
        printf("4. Count Books by Member\n");
        printf("5. Display All Records\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter member ID: ");
            scanf("%9s", member);

            count = 0;

            for (i = 0; i < n; i++) {
                if (strcmp(books[i].memberID, member) == 0)
                    count++;
            }

            if (count >= 3) {
                printf("Error! Member already has 3 books.\n");
                continue;
            }

            temp = realloc(books, (n + 1) * sizeof(struct Checkout));

            if (temp == NULL) {
                printf("Memory allocation failed!\n");
                break;
            }

            books = temp;

            strcpy(books[n].memberID, member);

            printf("Enter book title: ");
            scanf(" %59[^\n]", books[n].bookTitle);

            printf("Enter checkout date (day month year): ");
            scanf("%d %d %d",
                  &books[n].checkoutTime.day,
                  &books[n].checkoutTime.month,
                  &books[n].checkoutTime.year);

            printf("Enter return days: ");
            scanf("%d", &books[n].returnDueDays);

            if (books[n].checkoutTime.month < 1 ||
                books[n].checkoutTime.month > 12 ||
                books[n].checkoutTime.year < 1 ||
                books[n].checkoutTime.day < 1 ||
                books[n].checkoutTime.day >
                daysInMonth(books[n].checkoutTime.month,
                           books[n].checkoutTime.year) ||
                books[n].returnDueDays < 0) {
                printf("Invalid date or return days!\n");
                continue;
            }

            calculateDueDate(&books[n]);

            printf("Due date: %02d-%02d-%04d\n",
                   books[n].dueDate.day,
                   books[n].dueDate.month,
                   books[n].dueDate.year);

            n++;
            printf("Book checkout successful!\n");
        }

        else if (choice == 2) {
            printf("Enter book title to return: ");
            scanf(" %59[^\n]", title);

            index = -1;

            for (i = 0; i < n; i++) {
                if (strcmp(books[i].bookTitle, title) == 0) {
                    index = i;
                    break;
                }
            }

            if (index == -1) {
                printf("Book not found!\n");
            }
            else {
                for (i = index; i < n - 1; i++)
                    books[i] = books[i + 1];

                n--;

                if (n == 0) {
                    free(books);
                    books = NULL;
                }
                else {
                    temp = realloc(books, n * sizeof(struct Checkout));

                    if (temp != NULL)
                        books = temp;
                }

                printf("Book returned successfully!\n");
            }
        }

        else if (choice == 3) {
            printf("Enter today's date (day month year): ");
            scanf("%d %d %d",
                  &today.day, &today.month, &today.year);

            printf("\n===== OVERDUE BOOKS =====\n");

            for (i = 0; i < n; i++) {
                if (compareDate(today, books[i].dueDate) > 0) {
                    lateDays = 0;

                    // Count days between due date and today
                    struct Date d = books[i].dueDate;

                    while (compareDate(d, today) < 0) {
                        d.day++;
                        lateDays++;

                        if (d.day > daysInMonth(d.month, d.year)) {
                            d.day = 1;
                            d.month++;

                            if (d.month > 12) {
                                d.month = 1;
                                d.year++;
                            }
                        }
                    }

                    printf("\nBook: %s\n", books[i].bookTitle);
                    printf("Member: %s\n", books[i].memberID);
                    printf("Late days: %d\n", lateDays);
                    printf("Fine: Rs. %d\n", lateDays * 20);
                }
            }
        }

        else if (choice == 4) {
            for (i = 0; i < n; i++) {
                int alreadyCounted = 0;

                for (int j = 0; j < i; j++) {
                    if (strcmp(books[i].memberID,
                               books[j].memberID) == 0) {
                        alreadyCounted = 1;
                        break;
                    }
                }

                if (!alreadyCounted) {
                    count = 0;

                    for (int j = 0; j < n; j++) {
                        if (strcmp(books[i].memberID,
                                   books[j].memberID) == 0)
                            count++;
                    }

                    printf("%s has %d books.\n",
                           books[i].memberID, count);
                }
            }
        }

        else if (choice == 5) {
            printf("\n===== CHECKOUT RECORDS =====\n");

            for (i = 0; i < n; i++) {
                printf("\nBook: %s\n", books[i].bookTitle);
                printf("Member: %s\n", books[i].memberID);

                printf("Checkout: %02d-%02d-%04d\n",
                       books[i].checkoutTime.day,
                       books[i].checkoutTime.month,
                       books[i].checkoutTime.year);

                printf("Due: %02d-%02d-%04d\n",
                       books[i].dueDate.day,
                       books[i].dueDate.month,
                       books[i].dueDate.year);
            }
        }

        else if (choice != 6) {
            printf("Invalid choice!\n");
        }

    } while (choice != 6);

    free(books);

    return 0;
}