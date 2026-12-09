#ifndef CLASS_H
#define CLASS_H
typedef struct {
    int ID;
    char *name;
    int *studentIDs;
    int studentCount;
    int *disciplineIDs;
    int disciplineCount;
} Class;
extern Class *classes;
extern int numClasses;
#endif