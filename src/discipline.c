#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

    return 1;
}

int listDisciplines() {
    if (numDisciplines == 0) {
        changeColor(BLUE);
        printf("No disciplines registered.\n");
        changeColor(WHITE);
        return numDisciplines;
    }
    printLine();
    for (int i = 0; i < numDisciplines; i++) {
        printf("\n");
        if (listDiscipline(&disciplines[i]) == -1) {
            system("cls");
            changeColor(RED);
            printf("\n\tERROR! (NULL)\n");
            changeColor(WHITE);
            system("pause");
            return -1;
        }
        printLine();
    }
    printf("\n");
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
        changeColor(BLUE);
        printf("\nEnter the discipline name: ");
        changeColor(WHITE);
        while (readString(&discipline->name) == -1 || discipline->name[0] == '\0') {
            changeColor(RED);
            printf("\tInvalid name! Please re-enter: ");
            changeColor(WHITE);
        }

        changeColor(BLUE);
        printf("Enter the discipline ID: ");
        changeColor(WHITE);
        while (readInt(&discipline->ID) == -1 || discipline->ID <= 0) {
            changeColor(RED);
            printf("\tInvalid ID! Please re-enter: ");
            changeColor(WHITE);
        }

        changeColor(BLUE);
        printf("\nFinal results: \n");
        changeColor(WHITE);
        printLine();
        printf("\n");
        listDiscipline(discipline);
        printLine();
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
            printf("\n");
            system("pause");
            system("cls");
            showMenu("EDIT DISCIPLINE", BLUE);
            changeColor(WHITE);
        } else {
            numDisciplines++;
            quickSortDiscipline(disciplines, 0, numDisciplines);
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
    int searchID, returnedIndex;
    char op, opEdit;
    do {
        changeColor(BLUE);
        printf("Type the ID to search (0 to cancel): ");
        changeColor(WHITE);
        while (readInt(&searchID) == -1 || searchID < 0) {
            changeColor(RED);
            printf("\tInvalid ID! Please re-enter: ");
            changeColor(WHITE);
        }
        if (searchID == 0) {
            printf("\n");
            return -1;
        }
        returnedIndex = searchDiscipline(disciplines, 0, numDisciplines, searchID);
        if (returnedIndex == -1) {
            printf("Discipline not found.\n");
            return -1;
        }
        printLine();
        printf("\n");
        listDiscipline(&disciplines[returnedIndex]);
        printLine();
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
    do {
        Discipline discipline = disciplines[returnedIndex];
        discipline.name = malloc(strlen(disciplines[returnedIndex].name) + 1);
        if (discipline.name == NULL) {
            return -1;
        }
        strcpy(discipline.name, disciplines[returnedIndex].name);
        char *newName = NULL;
        int newID;
        changeColor(BLUE);
        printf("\nWhat would you like to edit?\n");
        printf("\t1 - Discipline name\n");
        printf("\t2 - Discipline ID\n");
        printf("\nEnter the option: ");
        changeColor(WHITE);
        while (readCharRestricted(&opEdit, "12", 4) == -1) {
            changeColor(RED);
            printf("\tInvalid option! Please re-enter (1/2): ");
            changeColor(WHITE);
        }
        if (opEdit == '1') {
            do {
                changeColor(BLUE);
                printf("\nType the new name (empty to cancel): ");
                changeColor(WHITE);
                while (readString(&newName) == -1) {
                    free(newName);
                    newName = NULL;
                    changeColor(RED);
                    printf("\tInvalid name! Please re-enter: ");
                    changeColor(WHITE);
                }
                if (newName[0] == '\0') {
                    free(newName);
                    free(discipline.name);
                    op = 'c';
                    break;
                }
                changeColor(BLUE);
                printf("\nIs the name \"%s\" correct? (y/n): ", newName);
                changeColor(WHITE);
                while (readCharRestricted(&op, "ynYN", 4) == -1) {
                    changeColor(RED);
                    printf("\tInvalid option! Please re-enter (y/n): ");
                    changeColor(WHITE);
                }
                if (tolower(op) == 'y') {
                    free(discipline.name);
                    discipline.name = newName;
                }
            } while (tolower(op) == 'n');
        } else {
            do {
                changeColor(BLUE);
                printf("\nType the new ID (0 to cancel): ");
                changeColor(WHITE);
                while (readInt(&newID) == -1 || newID < 0) {
                    changeColor(RED);
                    printf("\tInvalid ID! Please re-enter (0 to cancel): ");
                    changeColor(WHITE);
                }
                if (newID == 0) {
                    free(discipline.name);
                    op = 'c';
                    break;
                }
                changeColor(BLUE);
                printf("\nIs the ID \"%d\" correct? (y/n): ", newID);
                changeColor(WHITE);
                while (readCharRestricted(&op, "ynYN", 4) == -1) {
                    changeColor(RED);
                    printf("\tInvalid option! Please re-enter (y/n): ");
                    changeColor(WHITE);
                }
                if (tolower(op) == 'y') {
                    discipline.ID = newID;
                }
            } while (tolower(op) == 'n');
        }
        if (op == 'c') {
            printf("\n");
            system("pause");
            system("cls");
            showMenu("EDIT DISCIPLINE", BLUE);
            changeColor(WHITE);
            continue;
        }
        changeColor(BLUE);
        printLine();
        printf("\n");
        listDiscipline(&discipline);
        printLine();
        printf("\nIs this information correct? (y/n): ");
        while (readCharRestricted(&op, "ynYN", 4) == -1) {
            changeColor(RED);
            printf("\tInvalid option! Please re-enter (y/n): ");
            changeColor(WHITE);
        }
        if (tolower(op) == 'y') {
            free(disciplines[returnedIndex].name);
            disciplines[returnedIndex] = discipline;
            if (opEdit == '2') {
                quickSortDiscipline(disciplines, 0, numDisciplines);
            }
            printf("\n");
        } else {
            free(discipline.name);
        }
    } while (tolower(op) == 'n' || op == 'c');
    return 1;
}