#include "sorting.h"
#include "discipline.h"

void bubbleSort(int array[], int start, int end) {
    if (start >= end || start < 0 || end < 0) return;
    int aux;
    for (int i = 0; i < end - start - 1; i++) {
        for (int j = start; j < end - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                aux = array[j];
                array[j] = array[j + 1];
                array[j + 1] = aux;
            }
        }
    }
}

void quickSort(int array[], int start, int end) {
    if (start >= end || start < 0 || end < 0) return;
    int pivot = array[(start + end - 1) / 2], aux;
    int i = start;
    int j = end - 1;
    while (i <= j) {
        while (array[i] < pivot)
            i++;
        while (array[j] > pivot)
            j--;
        if (i <= j) {
            aux = array[i];
            array[i] = array[j];
            array[j] = aux;
            i++;
            j--;
        }
    }
    if (start < j) quickSort(array, start, j + 1);
    if (i < end) quickSort(array, i, end);
}

void quickSortDiscipline(Discipline disciplines[], int start, int end) {
    if (start >= end || start < 0 || end < 0) return;
    int pivot = disciplines[(start + end - 1) / 2].ID;
    Discipline aux;
    int i = start;
    int j = end - 1;
    while (i <= j) {
        while (disciplines[i].ID < pivot)
            i++;
        while (disciplines[j].ID > pivot)
            j--;
        if (i <= j) {
            aux = disciplines[i];
            disciplines[i] = disciplines[j];
            disciplines[j] = aux;
            i++;
            j--;
        }
    }
    if (start < j) quickSortDiscipline(disciplines, start, j + 1);
    if (i < end) quickSortDiscipline(disciplines, i, end);
}