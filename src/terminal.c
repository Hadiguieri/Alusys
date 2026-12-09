#include <stdio.h>
#include <windows.h>

#include "terminal.h"

void changeColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
void resetTerminal() {
    system("cls");
    system("color 07");
}

void showMenu(const char *txt, int color) {
    changeColor(color);
    int size = strlen(txt);
    printf("+");
    for (int i = 0; i < size; i++) {
        printf("-");
    }
    printf("+\n");
    printf("|%s|\n", txt);
    printf("+");
    for (int i = 0; i < size; i++) {
        printf("-");
    }
    printf("+\n");
}

void printLine() {
    printf("\n+");
    for (int i = 0; i < 98; i++)
        printf("-");
    printf("+\n");
}