/* Akshat Tanganiya - User Interface, Menu and Integration */
#include "parking.h"

void pauseScreen(void) {
    printf(DIM "\n  Press Enter to continue..." RESET);
    getchar();
}

void printBanner(void) {
    printf("\033[2J\033[H" CYAN BOLD);
    printf("  ╔════════════════════════════════════════╗\n");
    printf("  ║ SMART CAMPUS PARKING SYSTEM - By APEX  ║\n");
    printf("  ╚════════════════════════════════════════╝\n" RESET);
}

void printDashboard(void) {
    int freeSpaces = countFree();

    printf("\n  Availability  %s",
           freeSpaces == 0 ? RED : freeSpaces <= 2 ? YELLOW : GREEN);
    for (int i = 0; i < TOTAL_SPACES; i++)
        printf(i < TOTAL_SPACES - freeSpaces ? "■ " : "□ ");
    printf(" %d/%d free" RESET, freeSpaces, TOTAL_SPACES);
    if (freeSpaces == 0)
        printf(RED BOLD "  ● FULL" RESET);
    printf("\n  " DIM LINE RESET "\n");
}

void printSectionTitle(char title[]) {
    printBanner();
    printf("\n  " BOLD "%s" RESET "\n  " DIM LINE RESET "\n\n", title);
}

void showStatus(void) {
    printSectionTitle("PARKING STATUS");
    printDashboard();

    printf("\n  ┌──────┬──────────────┬─────────┐\n");
    printf("  │ Slot │ Vehicle      │ Since   │\n");
    printf("  ├──────┼──────────────┼─────────┤\n");
    for (int i = 0; i < TOTAL_SPACES; i++) {
        if (lot[i].reg[0] != '\0')
            printf("  │  %d   │ " YELLOW "%-12s" RESET " │ %02d:%02d   │\n",
                   i + 1, lot[i].reg, lot[i].entryTime / 60, lot[i].entryTime % 60);
        else
            printf("  │  %d   │ " DIM "%-12s" RESET " │ " DIM "--:--" RESET "   │\n",
                   i + 1, "- empty -");
    }
    printf("  └──────┴──────────────┴─────────┘\n");
    pauseScreen();
}

int main(void) {
    int choice;

#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    do {
        printBanner();
        printDashboard();
        printf("\n  " BOLD "[1]" RESET " Vehicle entry\n"
               "  " BOLD "[2]" RESET " Vehicle exit\n"
               "  " BOLD "[3]" RESET " Show status\n"
               "  " BOLD "[4]" RESET " Quit\n\n"
               "  Choose an option: ");

        if (scanf("%d", &choice) != 1)
            choice = 0;
        clearInput();

        switch (choice) {
            case 1: enterVehicle(); break;
            case 2: exitVehicle();  break;
            case 3: showStatus();   break;
            case 4:
                printf(CYAN "\n  Thank you for using Smart Campus Parking. Goodbye!\n\n" RESET);
                break;
            default:
                printf(RED "\n  ✘ Invalid choice. Please enter 1-4.\n" RESET);
                pauseScreen();
        }
    } while (choice != 4);

    return 0;
}
