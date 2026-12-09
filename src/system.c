#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "colors.h"
#include "discipline.h"
#include "input.h"
#include "system.h"
#include "terminal.h"

int numStudents = 0;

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

void initializeSystem() {
    showMenu("GRADING SYSTEM", BLUE);
    printf("\nWelcome to the Grading System!\n");
    system("pause");
    system("cls");
    systemOptions();
}

void systemOptions() {
    char op;
    Discipline *disciplines;
    do {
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
        /*if (op == '1'); registerDiscipline();
        else if (op == '2') listDisciplines();
        else if (op == '3') editDiscipline();
        else if (op == '4') deleteDiscipline();
        else if (op == '5') registerStudent();
        else if (op == '6') listStudents();
        else if (op == '7') editStudent();
        else if (op == '8') deleteStudent();
        else if (op == '9') enterGrade();*/
    } while (op != '0');
}