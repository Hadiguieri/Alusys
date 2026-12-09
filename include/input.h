#ifndef INPUT_H
#define INPUT_H
#include "verifications.h"
int readInt(int *numero);
int readString(char **str);
int readChar(char *c);
int readCharRestricted(char *c, const char *permitted, int num_args);
#endif