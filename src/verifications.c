#include <stdio.h>

#include <verifications.h>

int bufferOverflow() {
    int c;
    if ((c = getchar()) == '\n') return 0;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    return 1;
}
