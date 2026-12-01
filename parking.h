#ifndef PARKING_H
#define PARKING_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TOTAL_SPACES 5
#define FIRST_HOUR_FEE 2
#define EXTRA_HOUR_FEE 1
#define MAX_FEE 10

#define RESET  "\033[0m"
#define BOLD   "\033[1m"
#define DIM    "\033[2m"
#define RED    "\033[91m"
#define GREEN  "\033[92m"
#define YELLOW "\033[93m"
#define CYAN   "\033[96m"
#define LINE   "──────────────────────────────────────────"

struct Vehicle {
    char reg[20];
    int entryTime;
};

extern struct Vehicle lot[TOTAL_SPACES];

/* Person 1: vehicle and parking management */
void clearInput(void);
void readReg(char reg[]);
int readTime(char prompt[]);
int findSlot(char reg[]);
int countFree(void);
void enterVehicle(void);

/* Person 2: exit and billing */
int calculateFee(int minutes);
void printReceiptLine(char label[], char value[]);
void exitVehicle(void);

/* Person 3: interface and program integration */
void pauseScreen(void);
void printBanner(void);
void printDashboard(void);
void printSectionTitle(char title[]);
void showStatus(void);

#endif
