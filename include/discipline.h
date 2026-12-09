#ifndef DISCIPLINE_H
#define DISCIPLINE_H
#include "student.h"
typedef struct {
    Student *students;
    int *grades;
    int studentCount;
} Discipline;
int registerDiscipline(Discipline *disciplines);
#endif