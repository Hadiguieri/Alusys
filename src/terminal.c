#include <windows.h>

#include "terminal.h"

void changeColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
void resetTerminal() {
    system("cls");
    system("color 07");
}