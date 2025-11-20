#include <stdio.h> 
#include <stdlib.h>
#include "arrays.h"


int ran() {
    return (rand() % 256) - 128;
}


void populate_array(int *arr, int size) {
    arr[0] = 0; // First element is 0
    for (int i = 1; i < size; i++) {
        arr[i] = ran();
    }
}


void reverse_array(int *source, int *destination, int size) {
    for (int i = 0; i < size; i++) {
        destination[i] = source[size - 1 - i];
    }
}

void print_array(int *arr, int size) {
    printf("[");
    for (int i = 0; i < size; i++) {
        if (i > 0) printf(", ");
        printf("%d", arr[i]);
    }
    printf("]\n");
}
