#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "colors.h"
#include "discipline.h"
#include "input.h"
#include "system.h"
#include "terminal.h"

void initializeSystem() {
    showMenu("GRADING SYSTEM", BLUE);
    printf("\nWelcome to the Grading System!\n");
    system("pause");
    systemOptions();
}

void systemOptions() {
    char op;
    do {
        system("cls");
        showMenu("OPTIONS", BLUE);
        changeColor(WHITE);
        printf("\nChoose an option: \n");
        printf("\t1 - Register discipline\n");
        printf("\t2 - List disciplines\n");
        printf("\t3 - Edit discipline\n");
        printf("\t4 - Delete discipline\n");
        printf("\t5 - Register student\n");
        printf("\t6 - List students\n");
        printf("\t7 - Edit student\n");
        printf("\t8 - Delete student\n");
        printf("\t9 - Enter grade\n");
        printf("\t0 - Exit\n");
        changeColor(WHITE);
        printf("\nType the option: ");
        while (readCharRestricted(&op, "1234567890", 10) == -1) {
            changeColor(RED);
            printf("\tInvalid option! Please re-enter (0 - 9): ");
            changeColor(WHITE);
        }
        if (op == '1') {
            system("cls");
            showMenu("REGISTER DISCIPLINES", BLUE);
            changeColor(WHITE);
            registerDiscipline();
            system("pause");
        } else if (op == '2') {
            system("cls");
            showMenu("ALL DISCIPLINES", BLUE);
            changeColor(WHITE);
            listDisciplines();
            system("pause");
        }
    } while (op != '0');
}