#include "sorting.h"

void bubbleSort(int array[]) {
    int aux, size = sizeof(array) / sizeof(array[0]);
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[i] > array[i + 1]) {
                array[i + 1] = aux;
                array[i + 1] = array[i];
                array[i] = aux;
            }
        }
    }
}