#include <stdio.h>

struct LoyaltyCard {
    char customerName[30];
    int cardNumber;
    int cupsBought;
    float totalSpent;
};

void printCard(struct LoyaltyCard c) {
    printf("\n============================\n");
    printf("     BREW HAVEN LOYALTY CARD\n");
    printf("============================\n");
    printf("Name : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups : %d\n", c.cupsBought);
    printf("Spent : Rs. %.2f\n", c.totalSpent);
    printf("============================\n");
}

void addCups(struct LoyaltyCard *c, int cups, float pricePerCup) {
    c->cupsBought += cups;
    c->totalSpent += cups * pricePerCup;
}

int main() {
    struct LoyaltyCard c1, c2;
    int cups, bonus;
    float price;

    // Input first card
    printf("Enter first customer name: ");
    scanf(" %29[^\n]", c1.customerName);

    printf("Enter card number: ");
    scanf("%d", &c1.cardNumber);

    printf("Enter cups bought: ");
    scanf("%d", &c1.cupsBought);

    printf("Enter total amount spent: ");
    scanf("%f", &c1.totalSpent);

    // Input second card
    printf("\nEnter second customer name: ");
    scanf(" %29[^\n]", c2.customerName);

    printf("Enter card number: ");
    scanf("%d", &c2.cardNumber);

    printf("Enter cups bought: ");
    scanf("%d", &c2.cupsBought);

    printf("Enter total amount spent: ");
    scanf("%f", &c2.totalSpent);

    // Compare cups
    printf("\n--- Comparison ---\n");

    if (c1.cupsBought > c2.cupsBought)
        printf("%s bought more cups.\n", c1.customerName);
    else if (c2.cupsBought > c1.cupsBought)
        printf("%s bought more cups.\n", c2.customerName);
    else
        printf("Both customers bought equal cups.\n");

    // Print cards
    printCard(c1);
    printCard(c2);

    // Average spent per cup
    printf("\nAverage spent per cup:\n");

    if (c1.cupsBought > 0)
        printf("%s: Rs. %.2f\n", c1.customerName,
               c1.totalSpent / c1.cupsBought);

    if (c2.cupsBought > 0)
        printf("%s: Rs. %.2f\n", c2.customerName,
               c2.totalSpent / c2.cupsBought);

    // Assign tiers using switch
    printf("\n--- Customer Tiers ---\n");

    switch (c1.cupsBought / 10) {
        case 0:
            printf("%s: Bronze\n", c1.customerName);
            break;
        case 1:
        case 2:
            if (c1.cupsBought < 25)
                printf("%s: Silver\n", c1.customerName);
            else
                printf("%s: Gold\n", c1.customerName);
            break;
        case 3:
        case 4:
            printf("%s: Gold\n", c1.customerName);
            break;
        default:
            printf("%s: Platinum\n", c1.customerName);
    }

    switch (c2.cupsBought / 10) {
        case 0:
            printf("%s: Bronze\n", c2.customerName);
            break;
        case 1:
        case 2:
            if (c2.cupsBought < 25)
                printf("%s: Silver\n", c2.customerName);
            else
                printf("%s: Gold\n", c2.customerName);
            break;
        case 3:
        case 4:
            printf("%s: Gold\n", c2.customerName);
            break;
        default:
            printf("%s: Platinum\n", c2.customerName);
    }

    // Add cups to first customer
    printf("\nEnter extra cups for first customer: ");
    scanf("%d", &cups);

    printf("Enter price per cup: ");
    scanf("%f", &price);

    addCups(&c1, cups, price);

    // Add cups to second customer
    printf("\nEnter extra cups for second customer: ");
    scanf("%d", &cups);

    printf("Enter price per cup: ");
    scanf("%f", &price);

    addCups(&c2, cups, price);

    // Bonus cups using while loop
    bonus = 0;
    while (bonus < c1.cupsBought / 10)
        bonus++;

    c1.cupsBought += bonus;
    printf("\n%s received %d bonus cups.\n",
           c1.customerName, bonus);

    bonus = 0;
    while (bonus < c2.cupsBought / 10)
        bonus++;

    c2.cupsBought += bonus;
    printf("%s received %d bonus cups.\n",
           c2.customerName, bonus);

    // Print updated cards
    printf("\n--- Updated Loyalty Cards ---\n");
    printCard(c1);
    printCard(c2);

    return 0;
}