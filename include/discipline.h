#ifndef DISCIPLINE_H
#define DISCIPLINE_H
#include "student.h"
extern int numDisciplines;
typedef struct {
    Student *students;
    char *name;
    int classes[12];
    int studentCount;
    int classCount;
    int ID;
} Discipline;
extern Discipline *disciplines;
int registerDiscipline();
int listDiscipline(Discipline *discipline);
int listDisciplines();
int editDiscipline();
#endif