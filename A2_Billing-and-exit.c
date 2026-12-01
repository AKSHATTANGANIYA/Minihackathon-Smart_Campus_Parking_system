/* PERSON 2 - Vehicle Exit and Billing */
#include "parking.h"

int calculateFee(int minutes) {
    int hours = (minutes + 59) / 60; /* round up to whole hours */
    if (hours < 1) hours = 1;
    int fee = FIRST_HOUR_FEE + (hours - 1) * EXTRA_HOUR_FEE;
    return fee > MAX_FEE ? MAX_FEE : fee;
}

void printReceiptLine(char label[], char value[]) {
    printf("  │ %-9s : %-18s │\n", label, value);
}

void exitVehicle(void) {
    char reg[20], text[30];
    int t, slot;

    printSectionTitle("VEHICLE EXIT");
    readReg(reg);
    slot = findSlot(reg);

    if (slot == -1)
        printf(RED "\n  ✘ %s is not in the parking area.\n" RESET, reg);
    else if ((t = readTime("Exit time")) != -1) {
        int entry = lot[slot].entryTime;
        int minutes = t - entry;

        if (minutes < 0)
            printf(RED "  ✘ Exit time is before entry time (%02d:%02d).\n" RESET,
                   entry / 60, entry % 60);
        else {
            printf(GREEN "\n  ✔ Goodbye, %s! Here is your receipt:\n\n" RESET, reg);
            printf(CYAN "  ┌────────────────────────────────┐\n");
            printf("  │          PARKING RECEIPT       │\n");
            printf("  ├────────────────────────────────┤\n" RESET);
            printReceiptLine("Vehicle", reg);
            sprintf(text, "%02d:%02d", entry / 60, entry % 60);
            printReceiptLine("Entry", text);
            sprintf(text, "%02d:%02d", t / 60, t % 60);
            printReceiptLine("Exit", text);
            sprintf(text, "%dh %02dm", minutes / 60, minutes % 60);
            printReceiptLine("Duration", text);
            printf(CYAN "  ├────────────────────────────────┤\n" RESET);
            printf("  │ " BOLD "%-9s : " GREEN "$%-17d" RESET " │\n",
                   "TOTAL FEE", calculateFee(minutes));
            printf(CYAN "  └────────────────────────────────┘\n" RESET);

            lot[slot].reg[0] = '\0'; /* release the parking slot */
            printDashboard();
        }
    }
    pauseScreen();
}
