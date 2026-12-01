/* PERSON 1 - Vehicle and Parking Management */
#include "parking.h"

/* Shared parking data is defined here and used by the other files. */
struct Vehicle lot[TOTAL_SPACES] = {0};

void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void readReg(char reg[]) {
    printf("  Registration number: ");
    scanf("%19s", reg);
    clearInput();
    for (int i = 0; reg[i] != '\0'; i++)
        reg[i] = toupper((unsigned char)reg[i]);
}

int readTime(char prompt[]) {
    int h, m;
    printf("  %s " DIM "(HH:MM)" RESET ": ", prompt);
    int ok = scanf("%d:%d", &h, &m);
    clearInput();

    if (ok != 2)
        printf(RED "  ✘ Invalid format. Use HH:MM, e.g. 08:30\n" RESET);
    else if (h < 0 || h > 23 || m < 0 || m > 59)
        printf(RED "  ✘ Invalid time. Use 00:00 to 23:59.\n" RESET);
    else
        return h * 60 + m;

    return -1;
}

/* Returns the matching slot, or -1 if not found. */
int findSlot(char reg[]) {
    for (int i = 0; i < TOTAL_SPACES; i++)
        if (strcmp(lot[i].reg, reg) == 0)
            return i;
    return -1;
}

int countFree(void) {
    int count = 0;
    for (int i = 0; i < TOTAL_SPACES; i++)
        count += (lot[i].reg[0] == '\0');
    return count;
}

void enterVehicle(void) {
    char reg[20];
    int t, slot;

    printSectionTitle("VEHICLE ENTRY");
    readReg(reg);
    slot = findSlot("");

    if (findSlot(reg) != -1)
        printf(RED "\n  ✘ %s is already parked! Duplicate entry blocked.\n" RESET, reg);
    else if (slot == -1)
        printf(RED "\n  ✘ Parking is FULL. %s cannot enter.\n" RESET, reg);
    else if ((t = readTime("Entry time")) != -1) {
        strcpy(lot[slot].reg, reg);
        lot[slot].entryTime = t;
        printf(GREEN "\n  ✔ %s parked in slot %d at %02d:%02d\n" RESET,
               reg, slot + 1, t / 60, t % 60);
        printDashboard();
    }
    pauseScreen();
}
