#include <stdio.h>
#include <string.h>

struct Address {
    char street[40];
    char city[30];
    char postalCode[10];
};

struct TimeStamp {
    int hour;
    int minute;
    int second;
};

struct PizzaOrder {
    int orderID;
    char customerName[30];
    struct Address address;
    struct TimeStamp orderTime;
    struct TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};

void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b) {
    struct PizzaOrder temp = *a;
    *a = *b;
    *b = temp;
}

void printComparison(struct PizzaOrder *a, struct PizzaOrder *b) {
    printf("\n%-25s %-20s %-20s\n",
           "Information", a->customerName, b->customerName);

    printf("%-25s %-20d %-20d\n",
           "Order ID", a->orderID, b->orderID);

    printf("%-25s %-20s %-20s\n",
           "City", a->address.city, b->address.city);

    printf("%-25s %-20s %-20s\n",
           "Street", a->address.street, b->address.street);

    printf("%-25s %-20s %-20s\n",
           "Postal Code", a->address.postalCode,
           b->address.postalCode);

    printf("%-25s %-20c %-20c\n",
           "Pizza Size", a->pizzaSize, b->pizzaSize);

    printf("%-25s %-20.2f %-20.2f\n",
           "Price", a->price, b->price);
}

int main() {
    struct PizzaOrder a, b;
    int i, valid, minutes;
    int timeA, timeB;

    struct PizzaOrder *orders[2] = {&a, &b};

    for (i = 0; i < 2; i++) {
        printf("\nEnter Order %d details:\n", i + 1);

        printf("Order ID: ");
        scanf("%d", &orders[i]->orderID);

        printf("Customer name: ");
        scanf(" %29[^\n]", orders[i]->customerName);

        printf("Street: ");
        scanf(" %39[^\n]", orders[i]->address.street);

        printf("City: ");
        scanf(" %29[^\n]", orders[i]->address.city);

        printf("Postal code: ");
        scanf("%9s", orders[i]->address.postalCode);

        printf("Order time (hour minute second): ");
        scanf("%d %d %d",
              &orders[i]->orderTime.hour,
              &orders[i]->orderTime.minute,
              &orders[i]->orderTime.second);

        printf("Pizza size (S/M/L): ");
        scanf(" %c", &orders[i]->pizzaSize);

        printf("Price: ");
        scanf("%f", &orders[i]->price);
    }

    // Compare cities alphabetically
    printf("\n--- Alphabetical City Comparison ---\n");

    for (i = 0; a.address.city[i] != '\0' &&
                b.address.city[i] != '\0'; i++) {

        if (a.address.city[i] < b.address.city[i]) {
            printf("%s comes first alphabetically.\n",
                   a.address.city);
            break;
        }
        else if (a.address.city[i] > b.address.city[i]) {
            printf("%s comes first alphabetically.\n",
                   b.address.city);
            break;
        }
    }

    if (a.address.city[i] == '\0' &&
        b.address.city[i] == '\0')
        printf("Both cities are same.\n");
    else if (a.address.city[i] == '\0')
        printf("%s comes first alphabetically.\n",
               a.address.city);
    else if (b.address.city[i] == '\0')
        printf("%s comes first alphabetically.\n",
               b.address.city);

    // Validate postal codes
    for (i = 0; i < 2; i++) {
        int j = 0;
        valid = 1;

        while (orders[i]->address.postalCode[j] != '\0') {
            if (orders[i]->address.postalCode[j] < '0' ||
                orders[i]->address.postalCode[j] > '9') {
                valid = 0;
                break;
            }
            j++;
        }

        if (valid)
            printf("Order %d postal code: Valid\n", i + 1);
        else
            printf("Order %d postal code: Invalid\n", i + 1);
    }

    // Compare order times
    timeA = a.orderTime.hour * 3600 +
            a.orderTime.minute * 60 +
            a.orderTime.second;

    timeB = b.orderTime.hour * 3600 +
            b.orderTime.minute * 60 +
            b.orderTime.second;

    if (timeA < timeB)
        printf("\n%s placed the order earlier.\n", a.customerName);
    else if (timeB < timeA)
        printf("\n%s placed the order earlier.\n", b.customerName);
    else
        printf("\nBoth orders were placed at the same time.\n");

    // Swap orders
    printf("\nBefore swapping:\n");
    printf("Order A: %s\n", a.customerName);
    printf("Order B: %s\n", b.customerName);

    swapOrders(&a, &b);

    printf("\nAfter swapping:\n");
    printf("Order A: %s\n", a.customerName);
    printf("Order B: %s\n", b.customerName);

    // Add minutes to order time
    do {
        printf("\nEnter minutes to add (1-120): ");
        scanf("%d", &minutes);
    } while (minutes < 1 || minutes > 120);

    for (i = 0; i < 2; i++) {
        orders[i]->deliveryTime = orders[i]->orderTime;

        orders[i]->deliveryTime.minute += minutes;

        while (orders[i]->deliveryTime.minute >= 60) {
            orders[i]->deliveryTime.minute -= 60;
            orders[i]->deliveryTime.hour++;
        }

        if (orders[i]->deliveryTime.hour >= 24) {
            orders[i]->deliveryTime.hour = 0;
            printf("Next day delivery for %s\n",
                   orders[i]->customerName);
        }

        printf("%s delivery time: %02d:%02d:%02d\n",
               orders[i]->customerName,
               orders[i]->deliveryTime.hour,
               orders[i]->deliveryTime.minute,
               orders[i]->deliveryTime.second);
    }

    // Print comparison table
    printComparison(&a, &b);

    // Find higher price using for loop
    printf("\n--- Price Comparison ---\n");

    struct PizzaOrder *arr[2] = {&a, &b};
    int highest = 0;

    for (i = 1; i < 2; i++) {
        if (arr[i]->price > arr[highest]->price)
            highest = i;
    }

    printf("Higher price: %s\n", arr[highest]->customerName);
    printf("Price difference: Rs. %.2f\n",
           (a.price > b.price) ?
           a.price - b.price : b.price - a.price);

    return 0;
}