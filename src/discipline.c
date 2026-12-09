#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "algorithms.h"
#include "input.h"
#include "school.h"
#include "terminal.h"

int numDisciplines = 0;
Discipline *disciplines = NULL;

int listDiscipline(Discipline *discipline) {
    if (discipline == NULL) {
        return -1;
    }
    printf("\tDiscipline Name: %s\n", discipline->name);
    printf("\tDiscipline ID: %d\n", discipline->ID);
    printf("\tNumber of Students: %d\n", discipline->studentCount);
    printf("\tClasses: ");
    if (discipline->classCount == 0) printf("None");
    for (int i = 0; i < discipline->classCount; i++) {
        printf("%d%s", discipline->classes[i], i + 1 == discipline->classCount ? "" : ", ");
    }
    return 1;
}

int listDisciplines() {
    if (numDisciplines == 0) {
        changeColor(BLUE);
        printf("No disciplines registered.\n");
        changeColor(WHITE);
        return numDisciplines;
    }
    printf("+");
    for (int i = 0; i < 98; i++)
        printf("-");
    printf("+\n");
    for (int i = 0; i < numDisciplines; i++) {
        if (listDiscipline(&disciplines[i]) == -1) {
            system("cls");
            changeColor(RED);
            printf("\n\tERROR! (NULL)\n");
            changeColor(WHITE);
            system("pause");
            return -1;
        }
        printf("\n+");
        for (int i = 0; i < 98; i++)
            printf("-");
        printf("+\n\n");
    }
    return numDisciplines;
}

int registerDiscipline() {
    char op = 'n';

    do {
        Discipline *tempDiscipline =
            realloc(disciplines, (numDisciplines + 1) * sizeof(Discipline));
        if (tempDiscipline == NULL) {
            return -1;
        }
        disciplines = tempDiscipline;
        Discipline *discipline = &disciplines[numDisciplines];
        discipline->name = NULL;
        discipline->students = NULL;
        discipline->studentCount = 0;
        discipline->classCount = 0;
        printf("\nEnter the discipline name: ");
        while (readString(&discipline->name) == -1 || discipline->name[0] == '\0') {
            changeColor(RED);
            printf("\tInvalid name! Please re-enter: ");
            changeColor(WHITE);
        }

        printf("Enter the class ID: ");
        while (readInt(&discipline->ID) == -1 || discipline->ID < 0) {
            changeColor(RED);
            printf("\tInvalid ID! Please re-enter: ");
            changeColor(WHITE);
        }

        printf("Enter the amount of students in the class: ");
        while (readInt(&discipline->studentCount) == -1 || discipline->studentCount < 0) {
            changeColor(RED);
            printf("\tInvalid amount! Please re-enter: ");
            changeColor(WHITE);
        }
        Student *tempStudent = calloc(discipline->studentCount, sizeof(Student));
        if (tempStudent == NULL) {
            free(discipline->name);
            discipline->name = NULL;
            return -1;
        }
        discipline->students = tempStudent;

        printf("Enter the classes the discipline belongs to (1-12, 0 to stop) \n");
        while (discipline->classCount < 12) {
            printf("\tEnter the %d", discipline->classCount + 1);
            if (discipline->classCount == 0)
                printf("st");
            else if (discipline->classCount == 1)
                printf("nd");
            else if (discipline->classCount == 2)
                printf("rd");
            else
                printf("th");
            printf(" class: ");
            while (readInt(&discipline->classes[discipline->classCount]) == -1 ||
                   discipline->classes[discipline->classCount] < 0 ||
                   discipline->classes[discipline->classCount] > 12) {
                changeColor(RED);
                printf("\t\tInvalid class! Please re-enter: ");
                changeColor(WHITE);
            }
            if (discipline->classes[discipline->classCount] == 0) {
                break;
            }
            discipline->classCount++;
        }

        quickSort(discipline->classes, 0, discipline->classCount - 1);

        changeColor(BLUE);
        printf("\nFinal results: \n");
        changeColor(WHITE);
        listDiscipline(discipline);

        changeColor(BLUE);
        printf("\n\nIs the information correct? (y/n): ");
        changeColor(WHITE);
        while (readCharRestricted(&op, "ynYN", 4) == -1) {
            changeColor(RED);
            printf("\tInvalid option! Please re-enter (y/n): ");
            changeColor(WHITE);
        }
        if (tolower(op) == 'n') {
            op = 'y';
            free(discipline->name);
            free(discipline->students);
            printf("\n");
            system("pause");
            system("cls");
            showMenu("EDIT DISCIPLINE", BLUE);
            changeColor(WHITE);
        } else {
            numDisciplines++;
            changeColor(BLUE);
            printf("\nDo you want to register another discipline? (y/n): ");
            changeColor(WHITE);
            while (readCharRestricted(&op, "ynYN", 4) == -1) {
                changeColor(RED);
                printf("\tInvalid option! Please re-enter (y/n): ");
                changeColor(WHITE);
            }
            if (tolower(op) == 'y') {
                printf("\n");
                system("pause");
                system("cls");
                showMenu("EDIT DISCIPLINE", BLUE);
                changeColor(WHITE);
            }
        }
    } while (tolower(op) == 'y');
    return 0;
}

int editDiscipline() {
    if (numDisciplines == 0) {
        changeColor(BLUE);
        printf("No disciplines registered.\n");
        changeColor(WHITE);
        return numDisciplines;
    }
    int searchID;
    char op;
    do {
        printf("Type the ID to search: ");
        while (readInt(&searchID) == -1 || searchID < 0) {
            changeColor(RED);
            printf("\tInvalid ID! Please re-enter: ");
            changeColor(WHITE);
        }
        int returnedIndex = searchDiscipline(disciplines, 0, numDisciplines, searchID);
        if (returnedIndex == -1) {
            printf("Discipline not found.\n");
            return -1;
        }
        printf("+");
        for (int i = 0; i < 98; i++)
            printf("-");
        printf("+\n");
        listDiscipline(&disciplines[returnedIndex]);
        printf("\n+");
        for (int i = 0; i < 98; i++)
            printf("-");
        printf("+\n");
        changeColor(BLUE);
        printf("\nIs this the right discipline? (y/n): ");
        changeColor(WHITE);
        while (readCharRestricted(&op, "ynYN", 4) == -1) {
            changeColor(RED);
            printf("\tInvalid option! Please re-enter (y/n): ");
            changeColor(WHITE);
        }
        if (tolower(op) == 'n') {
            printf("\n");
            system("pause");
            system("cls");
            showMenu("EDIT DISCIPLINE", BLUE);
            changeColor(WHITE);
        }
    } while (tolower(op) == 'n');
}