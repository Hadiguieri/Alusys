#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "input.h"
#include "verifications.h"

int readInt(int *numero) {
    if (numero == NULL) {
        return -1;
    }
    char *str = NULL;
    int tamanho = readString(&str);
    if (tamanho == 0 || tamanho == -1) {
        free(str);
        return -1;
    }
    if ((!isdigit((unsigned char)str[0]) && str[0] != '-') || (str[0] == '-' && tamanho == 1)) {
        free(str);
        return -1;
    }
    for (int i = str[0] == '-' ? 1 : 0; i < tamanho; i++) {
        if (!isdigit((unsigned char)str[i])) {
            free(str);
            return -1;
        }
    }
    errno = 0;
    long int val = strtol(str, NULL, 10);
    if (errno == ERANGE) {
        free(str);
        return -1;
    }
    if (val > INT_MAX || val < INT_MIN) {
        free(str);
        return -1;
    }
    *numero = val;
    free(str);
    return 1;
}

int readString(char **str) {
    if (str == NULL) return -1;
    char *temp = NULL;
    int c;
    size_t max = 8, qnt = 0;
    temp = realloc((*str), max);
    if (temp == NULL) {
        free(*str);
        *str = NULL;
        return -1;
    }
    (*str) = temp;
    (*str)[0] = '\0';
    while ((c = getchar()) != '\n' && c != EOF) {
        if (qnt >= INT_MAX) {
            free(*str);
            *str = NULL;
            return -1;
        }
        if (qnt + 1 == max) {
            if (max >= SIZE_MAX / 2) {
                free(*str);
                *str = NULL;
                return -1;
            }
            max *= 2;
            temp = realloc((*str), max);
            if (temp == NULL) {
                free(*str);
                *str = NULL;
                return -1;
            }
            (*str) = temp;
        }
        (*str)[qnt++] = c;
        (*str)[qnt] = '\0';
    }
    if (c == EOF) {
        free(*str);
        *str = NULL;
        return -1;
    }
    (*str)[qnt] = '\0';
    return qnt;
}

int readChar(char *c) {
    if (c == NULL) return -1;
    if (scanf(" %c", c) != 1 || bufferOverflow()) return -1;
    return *c;
}

int readCharRestricted(char *c, const char *permitted, int numArgs) {
    if (c == NULL || permitted == NULL || numArgs <= 0) return -1;
    if (readChar(c) == -1) {
        return -1;
    }
    for (int i = 0; i < numArgs; i++) {
        if ((*c) == permitted[i]) {
            return *c;
        }
    }
    return -1;
}