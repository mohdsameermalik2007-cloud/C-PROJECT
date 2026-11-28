#include <stdio.h>
#include <string.h>

#define MAX_SLOTS 10

typedef struct {
    int slot_no;
    int occupied;
    char reg_no[20];
    int hours;
} Slot;

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int calculateFee(int hrs) {
    if (hrs <= 0) {
        return 0;
    }
    if (hrs == 1) {
        return 10;
    }
    if (hrs <= 4) {
        return 10 + 50;
    }
    return 10 + 50 + (hrs - 4) * 80;
}

void displayStatus(Slot slots[], int size) {
    int free_count = 0;
    printf("\n--- Campus Parking Status ---\n");
    for (int i = 0; i < size; i++) {
        if (slots[i].occupied) {
            printf("Slot %2d: OCCUPIED | Vehicle: %-12s | Planned: %d hr(s)\n",
                   slots[i].slot_no, slots[i].reg_no, slots[i].hours);
        } else {
            printf("Slot %2d: AVAILABLE\n", slots[i].slot_no);
            free_count++;
        }
    }
    printf("Available Spaces: %d / %d\n", free_count, size);
}

int findVehicle(Slot slots[], int size, const char reg[]) {
    for (int i = 0; i < size; i++) {
        if (slots[i].occupied && strcmp(slots[i].reg_no, reg) == 0) {
            return i;
        }
    }
    return -1;
}

int findFreeSlot(Slot slots[], int size) {
    for (int i = 0; i < size; i++) {
        if (!slots[i].occupied) {
            return i;
        }
    }
    return -1;
}

void vehicleEntry(Slot slots[], int size) {
    char reg[20];
    int hours;

    int idx = findFreeSlot(slots, size);
    if (idx == -1) {
        printf("\nParking lot is FULL! No spaces available.\n");
        return;
    }

    printf("Enter vehicle registration number: ");
    if (scanf(" %19[^\n]", reg) != 1) {
        clearBuffer();
        printf("Invalid vehicle number!\n");
        return;
    }
    clearBuffer();

    if (findVehicle(slots, size, reg) != -1) {
        printf("Error: Vehicle '%s' is already parked inside!\n", reg);
        return;
    }

    printf("Enter expected parking duration in hours (1-24): ");
    if (scanf("%d", &hours) != 1 || hours < 1 || hours > 24) {
        clearBuffer();
        printf("Invalid duration! Enter hours between 1 and 24.\n");
        return;
    }
    clearBuffer();

    slots[idx].occupied = 1;
    strcpy(slots[idx].reg_no, reg);
    slots[idx].hours = hours;
    printf("Success: Vehicle '%s' assigned to Slot %d.\n", reg, slots[idx].slot_no);
}

void printBill(int slot_no, const char reg[], int planned_hrs, int actual_hrs) {
    int total = calculateFee(actual_hrs);
    printf("\n========================================\n");
    printf("       CAMPUS PARKING BILL RECEIPT      \n");
    printf("========================================\n");
    printf("Slot Number      : %d\n", slot_no);
    printf("Vehicle Number   : %s\n", reg);
    printf("Planned Hours    : %d hr(s)\n", planned_hrs);
    printf("Actual Hours     : %d hr(s)\n", actual_hrs);
    printf("Slab Rates       : 1st hr Rs.10 | Next 3 hrs Rs.50 | >4 hrs Rs.80/hr\n");
    printf("----------------------------------------\n");
    printf("Total Payable    : Rs. %d\n", total);
    printf("========================================\n");
}

void vehicleExit(Slot slots[], int size) {
    char reg[20];
    int actual_hours;

    printf("Enter vehicle registration number for exit: ");
    if (scanf(" %19[^\n]", reg) != 1) {
        clearBuffer();
        printf("Invalid vehicle number!\n");
        return;
    }
    clearBuffer();

    int idx = findVehicle(slots, size, reg);
    if (idx == -1) {
        printf("Vehicle '%s' not found in parking lot.\n", reg);
        return;
    }

    printf("Enter actual parked hours (1-48): ");
    if (scanf("%d", &actual_hours) != 1 || actual_hours < 1 || actual_hours > 48) {
        clearBuffer();
        printf("Invalid hours entered! Exit cancelled.\n");
        return;
    }
    clearBuffer();

    printBill(slots[idx].slot_no, slots[idx].reg_no, slots[idx].hours, actual_hours);

    slots[idx].occupied = 0;
    slots[idx].reg_no[0] = '\0';
    slots[idx].hours = 0;
}

int main() {
    Slot slots[MAX_SLOTS];
    int choice = 0;

    for (int i = 0; i < MAX_SLOTS; i++) {
        slots[i].slot_no = i + 1;
        slots[i].occupied = 0;
        slots[i].reg_no[0] = '\0';
        slots[i].hours = 0;
    }

    do {
        printf("\n=== Smart Campus Parking System ===\n");
        printf("1. Vehicle Entry\n");
        printf("2. Vehicle Exit & Generate Bill\n");
        printf("3. View Parking Status\n");
        printf("4. Exit System\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            clearBuffer();
            printf("Invalid input! Please enter a number (1-4).\n");
            continue;
        }
        clearBuffer();

        switch (choice) {
            case 1:
                vehicleEntry(slots, MAX_SLOTS);
                break;
            case 2:
                vehicleExit(slots, MAX_SLOTS);
                break;
            case 3:
                displayStatus(slots, MAX_SLOTS);
                break;
            case 4:
                printf("Exiting Smart Campus Parking System. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Select options 1 to 4.\n");
        }
    } while (choice != 4);

    return 0;
}