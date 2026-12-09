#ifndef TERMINAL_H
#define TERMINAL_H
#include "colors.h"
void changeColor(int color);
void resetTerminal();
void showMenu(const char *txt, int color);
void printLine();
#endif