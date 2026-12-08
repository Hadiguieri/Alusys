#include "searching.h"

int binarySearch(int array[], int start, int end, int item) {
    if (start >= end) return -1;
    int mid = (end + start) / 2;
    if (item == array[mid])
        return mid;
    else if (item < array[mid])
        return binarySearch(array, start, mid, item);
    else
        return binarySearch(array, mid + 1, end, item);
}