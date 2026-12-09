#ifndef DISCIPLINE_H
#define DISCIPLINE_H
typedef struct {
    char *name;
    int ID;
} Discipline;
extern Discipline *disciplines;
extern int numDisciplines;
int registerDiscipline();
int listDiscipline(Discipline *discipline);
int listDisciplines();
int editDiscipline();
#endif