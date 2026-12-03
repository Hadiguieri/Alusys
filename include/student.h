#ifndef STUDENT_H
#define STUDENT_H
extern int numStudents;
typedef struct {
    char *name;
    float grade;
    int age;
    int class;
    int ID;
    int absences;
} Student;
#endif