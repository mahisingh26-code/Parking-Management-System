#include <stdio.h>
#include <string.h>

#define TOTAL_SLOTS 10

struct Vehicle {
    char number[20];
    char type[10];
    int slot;
};

struct Vehicle parking[TOTAL_SLOTS];
int count = 0;

// Save parking records
void saveData() {
    FILE *fp = fopen("parking.txt", "w");

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s %s %d\n",
                parking[i].number,
                parking[i].type,
                parking[i].slot);
    }

    fclose(fp);
}

// Load saved records
void loadData() {
    FILE *fp = fopen("parking.txt", "r");

    if (fp == NULL)
        return;

    count = 0;

    while (count < TOTAL_SLOTS &&
           fscanf(fp, "%19s %9s %d",
                  parking[count].number,
                  parking[count].type,
                  &parking[count].slot) == 3) {
        count++;
    }

    fclose(fp);
}

// Find vehicle
int findVehicle(char number[]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(parking[i].number, number) == 0)
            return i;
    }

    return -1;
}

// Display available slots
void showSlots() {
    printf("\n--- PARKING STATUS ---\n");

    for (int slot = 1; slot <= TOTAL_SLOTS; slot++) {
        int occupied = 0;

        for (int i = 0; i < count; i++) {
            if (parking[i].slot == slot) {
                occupied = 1;
                break;
            }
        }

        printf("Slot %d : %s\n",
               slot, occupied ? "Occupied" : "Available");
    }

    printf("\nAvailable slots: %d\n",
           TOTAL_SLOTS - count);
}

// Park a vehicle
void parkVehicle() {
    if (count >= TOTAL_SLOTS) {
        printf("\nParking is FULL!\n");
        return;
    }

    char number[20];
    char type[10];

    printf("\nEnter vehicle number: ");
    scanf("%19s", number);

    if (findVehicle(number) != -1) {
        printf("This vehicle is already parked!\n");
        return;
    }

    printf("Enter vehicle type (Car/Bike): ");
    scanf("%9s", type);

    if (strcmp(type, "Car") != 0 &&
        strcmp(type, "car") != 0 &&
        strcmp(type, "Bike") != 0 &&
        strcmp(type, "bike") != 0) {
        printf("Invalid vehicle type!\n");
        return;
    }

    int slot;

    for (slot = 1; slot <= TOTAL_SLOTS; slot++) {
        int occupied = 0;

        for (int i = 0; i < count; i++) {
            if (parking[i].slot == slot) {
                occupied = 1;
                break;
            }
        }

        if (!occupied)
            break;
    }

    strcpy(parking[count].number, number);
    strcpy(parking[count].type, type);
    parking[count].slot = slot;

    count++;

    saveData();

    printf("\nVehicle parked successfully!\n");
    printf("Allocated Slot: %d\n", slot);
}

// Remove vehicle and calculate fee
void exitVehicle() {
    char number[20];
    int hours;

    printf("\nEnter vehicle number: ");
    scanf("%19s", number);

    int index = findVehicle(number);

    if (index == -1) {
        printf("Vehicle not found!\n");
        return;
    }

    printf("Enter parking hours: ");
    if (scanf("%d", &hours) != 1 || hours <= 0) {
        printf("Invalid hours!\n");
        return;
    }

    int rate;

    if (strcmp(parking[index].type, "Car") == 0 ||
        strcmp(parking[index].type, "car") == 0) {
        rate = 30;
    } else {
        rate = 15;
    }

    int fee = rate * hours;

    printf("\n--- PARKING BILL ---\n");
    printf("Vehicle Number: %s\n", parking[index].number);
    printf("Vehicle Type: %s\n", parking[index].type);
    printf("Parking Hours: %d\n", hours);
    printf("Total Fee: Rs. %d\n", fee);

    for (int i = index; i < count - 1; i++) {
        parking[i] = parking[i + 1];
    }

    count--;

    saveData();

    printf("\nVehicle exited successfully!\n");
}

// Display parked vehicles
void showVehicles() {
    printf("\n--- PARKED VEHICLES ---\n");

    if (count == 0) {
        printf("No vehicles parked currently.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\nVehicle Number: %s\n", parking[i].number);
        printf("Vehicle Type: %s\n", parking[i].type);
        printf("Parking Slot: %d\n", parking[i].slot);
    }
}

// Main function
int main() {
    int choice;

    loadData();

    printf("================================\n");
    printf("   SMART PARKING MANAGEMENT\n");
    printf("================================\n");

    do {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Park Vehicle\n");
        printf("2. Exit Vehicle\n");
        printf("3. View Parking Slots\n");
        printf("4. View Parked Vehicles\n");
        printf("5. Exit Program\n");
        printf("===============================\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            continue;
        }

        switch (choice) {
            case 1:
                parkVehicle();
                break;

            case 2:
                exitVehicle();
                break;

            case 3:
                showSlots();
                break;

            case 4:
                showVehicles();
                break;

            case 5:
                printf("\nThank you for using Smart Parking System!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 5);

    return 0;
}