#include <stdio.h>
#include <stdlib.h>

struct Rental {
    char customerName[50];
    char carType;
    int duration;
    char unit;
    float totalCost;
};

int main() {
    struct Rental *r = NULL;
    struct Rental *temp;

    int n = 0, choice, i;
    int fleetE = 5, fleetS = 5, fleetL = 3;
    int highest = 0;

    float hours, rate, discount, tax;
    float revenue = 0, totalHours = 0;
    float revenueE = 0, revenueS = 0, revenueL = 0;

    do {
        printf("\n===== CAR RENTAL SYSTEM =====\n");
        printf("1. Add Rental\n");
        printf("2. Display Invoices and Summary\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            temp = realloc(r, (n + 1) * sizeof(struct Rental));

            if (temp == NULL) {
                printf("Memory allocation failed!\n");
                break;
            }

            r = temp;

            printf("Enter customer name: ");
            scanf(" %49[^\n]", r[n].customerName);

            printf("Car Type (E=Economy, S=Sedan, L=Luxury): ");
            scanf(" %c", &r[n].carType);

            if (r[n].carType == 'E' || r[n].carType == 'e') {
                if (fleetE == 0) {
                    printf("Economy cars unavailable!\n");
                    continue;
                }
                fleetE--;
                rate = 500;
            }
            else if (r[n].carType == 'S' || r[n].carType == 's') {
                if (fleetS == 0) {
                    printf("Sedan cars unavailable!\n");
                    continue;
                }
                fleetS--;
                rate = 800;
            }
            else if (r[n].carType == 'L' || r[n].carType == 'l') {
                if (fleetL == 0) {
                    printf("Luxury cars unavailable!\n");
                    continue;
                }
                fleetL--;
                rate = 1500;
            }
            else {
                printf("Invalid car type!\n");
                continue;
            }

            printf("Enter duration: ");
            scanf("%d", &r[n].duration);

            printf("Unit (H=Hours, D=Days): ");
            scanf(" %c", &r[n].unit);

            if (r[n].duration <= 0) {
                printf("Invalid duration!\n");
                continue;
            }

            if (r[n].unit == 'D' || r[n].unit == 'd') {
                hours = r[n].duration * 24.0;
                rate *= 24;
            }
            else if (r[n].unit == 'H' || r[n].unit == 'h') {
                hours = r[n].duration;
            }
            else {
                printf("Invalid unit!\n");
                continue;
            }

            // Calculate discount
            discount = 0;

            if (hours > 7 * 24)
                discount = 0.10;
            else if (hours > 3 * 24)
                discount = 0.05;

            float original = rate * r[n].duration;
            float discountAmount = original * discount;
            float afterDiscount = original - discountAmount;

            tax = afterDiscount * 0.16;

            r[n].totalCost = afterDiscount + tax;

            totalHours += hours;
            revenue += r[n].totalCost;

            if (r[n].carType == 'E' || r[n].carType == 'e')
                revenueE += r[n].totalCost;
            else if (r[n].carType == 'S' || r[n].carType == 's')
                revenueS += r[n].totalCost;
            else
                revenueL += r[n].totalCost;

            printf("Rental added successfully!\n");

            printf("\n===== INVOICE =====\n");
            printf("Customer: %s\n", r[n].customerName);
            printf("Duration: %d %c\n", r[n].duration, r[n].unit);
            printf("Original amount: Rs. %.2f\n", original);
            printf("Discount: Rs. %.2f\n", discountAmount);
            printf("Tax (16%%): Rs. %.2f\n", tax);
            printf("Total: Rs. %.2f\n", r[n].totalCost);

            n++;
        }

        else if (choice == 2) {
            if (n == 0) {
                printf("No rentals available!\n");
                continue;
            }

            printf("\n===== ALL RENTALS =====\n");

            for (i = 0; i < n; i++) {
                printf("\nCustomer: %s\n", r[i].customerName);
                printf("Car Type: %c\n", r[i].carType);
                printf("Duration: %d %c\n", r[i].duration, r[i].unit);
                printf("Total Cost: Rs. %.2f\n", r[i].totalCost);
            }

            // Find highest rental duration
            for (i = 1; i < n; i++) {
                float current = (r[i].unit == 'D' || r[i].unit == 'd')
                                ? r[i].duration * 24.0
                                : r[i].duration;

                float previous = (r[highest].unit == 'D' ||
                                  r[highest].unit == 'd')
                                 ? r[highest].duration * 24.0
                                 : r[highest].duration;

                if (current > previous)
                    highest = i;
            }

            printf("\n===== DAILY SUMMARY =====\n");
            printf("Total revenue: Rs. %.2f\n", revenue);
            printf("Total rental hours: %.2f\n", totalHours);
            printf("Average rental duration: %.2f hours\n",
                   totalHours / n);

            printf("Highest duration customer: %s\n",
                   r[highest].customerName);

            printf("Economy revenue: Rs. %.2f\n", revenueE);
            printf("Sedan revenue: Rs. %.2f\n", revenueS);
            printf("Luxury revenue: Rs. %.2f\n", revenueL);
        }

        else if (choice != 3) {
            printf("Invalid choice!\n");
        }

    } while (choice != 3);

    free(r);

    return 0;
}