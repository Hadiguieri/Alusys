#include "sorting.h"
#include "discipline.h"

void bubbleSort(int array[], int start, int end) {
    if (start > end || start == end || start < 0 || end < 0) return;
    int aux, size = end - start;
    for (int i = 0; i < size - 1; i++) {
        for (int j = start; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                aux = array[j];
                array[j] = array[j + 1];
                array[j + 1] = aux;
            }
        }
    }
}

void quickSort(int array[], int start, int end) {
    if (start >= end) return;
    int pivot = array[(start + end) / 2], aux;
    int i = start;
    int j = end;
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
    if (start < j) quickSort(array, start, j);
    if (i < end) quickSort(array, i, end);
}

void quickSortDiscipline(Discipline disciplines[], int start, int end) {
    if (start >= end) return;
    int pivot = disciplines[(start + end) / 2].ID;
    Discipline aux;
    int i = start;
    int j = end;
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
    if (start < j) quickSortDiscipline(disciplines, start, j);
    if (i < end) quickSortDiscipline(disciplines, i, end);
}