#include <stdio.h>
#include <stdlib.h>

struct Device {
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn;
    int level;
    float hoursUsed;
};

void toggleDevice(struct Device *d) {
    if (d->isOn == 1) {
        d->isOn = 0;
        d->level = 0;
    }
    else {
        d->isOn = 1;
        d->level = 3;
    }
}

void setLevel(struct Device *d, int newLevel) {
    if (newLevel < 0 || newLevel > 5) {
        printf("Invalid level!\n");
    }
    else if (d->isOn == 0) {
        printf("Turn ON the device first!\n");
    }
    else {
        d->level = newLevel;
        printf("Level updated successfully.\n");
    }
}

float calculatePowerUsage(struct Device *d, float hours) {
    if (d->isOn == 1)
        return d->powerRating * hours * (d->level / 5.0);

    return 0;
}

void updateHours(struct Device *d, float hours) {
    if (d->isOn == 1)
        d->hoursUsed += hours;
}

void printDeviceStatus(struct Device *d) {
    char *type;

    if (d->deviceType == 'L')
        type = "Light";
    else if (d->deviceType == 'F')
        type = "Fan";
    else
        type = "AC";

    printf("%s [%s] : %s (Level %d) : %.2fW : %.2f hrs\n",
           d->deviceName, type,
           d->isOn ? "ON" : "OFF",
           d->level, d->powerRating, d->hoursUsed);
}

void masterOff(struct Device *devices, int n) {
    struct Device *ptr;

    for (ptr = devices; ptr < devices + n; ptr++) {
        ptr->isOn = 0;
        ptr->level = 0;
    }
}

int main() {
    int n, i, newLevel;
    int onCount = 0;
    int highestHours = 0;
    float hours, totalPower = 0;
    float usage, maxPower = 0;
    float totalCost;

    printf("Enter number of devices: ");
    scanf("%d", &n);

    struct Device *devices = malloc(n * sizeof(struct Device));

    if (devices == NULL) {
        printf("Memory allocation failed!");
        return 1;
    }

    for (i = 0; i < n; i++) {
        struct Device *ptr = &devices[i];

        printf("\nDevice %d name: ", i + 1);
        scanf(" %29[^\n]", ptr->deviceName);

        printf("Type (L/F/C): ");
        scanf(" %c", &ptr->deviceType);

        printf("Power rating: ");
        scanf("%f", &ptr->powerRating);

        printf("State (1=ON, 0=OFF): ");
        scanf("%d", &ptr->isOn);

        printf("Level (0-5): ");
        scanf("%d", &ptr->level);

        printf("Hours used: ");
        scanf("%f", &ptr->hoursUsed);

        if (ptr->isOn == 0)
            ptr->level = 0;
    }

    // Toggle and set levels
    for (i = 0; i < n; i++) {
        struct Device *ptr = &devices[i];

        printf("\nToggle %s? (1=Yes, 0=No): ", ptr->deviceName);
        int choice;
        scanf("%d", &choice);

        if (choice == 1)
            toggleDevice(ptr);

        if (ptr->isOn == 1) {
            printf("Enter new level (0-5): ");
            scanf("%d", &newLevel);
            setLevel(ptr, newLevel);
        }

        printf("Enter additional hours: ");
        scanf("%f", &hours);
        updateHours(ptr, hours);
    }

    // Pointer-based analysis
    for (i = 0; i < n; i++) {
        struct Device *ptr = &devices[i];

        if (ptr->isOn == 1)
            onCount++;

        usage = calculatePowerUsage(ptr, ptr->hoursUsed);

        totalPower += usage;

        if (usage > maxPower) {
            maxPower = usage;
            highestHours = i;
        }

        printDeviceStatus(ptr);
    }

    printf("\nDevices ON: %d\n", onCount);
    printf("Total power consumption: %.2f Wh\n", totalPower);

    if (maxPower > 0)
        printf("Highest power device: %s (%.2f Wh)\n",
               devices[highestHours].deviceName, maxPower);

    // Highest hours warning
    highestHours = 0;

    for (i = 1; i < n; i++) {
        if (devices[i].hoursUsed > devices[highestHours].hoursUsed)
            highestHours = i;
    }

    if (devices[highestHours].hoursUsed > 8)
        printf("Warning: %s used more than 8 hours!\n",
               devices[highestHours].deviceName);

    // Master OFF
    masterOff(devices, n);

    printf("\nAll devices turned OFF.\n");

    // Daily energy cost
    totalCost = (totalPower / 1000.0) * 15;

    printf("Daily energy cost: Rs. %.2f\n", totalCost);

    free(devices);

    return 0;
}