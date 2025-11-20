#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    int arr1[SIZE]; 
    int arr2[SIZE];  
    int *ptr1 = arr1; 
    int *ptr2 = arr2;  

    srand(time(0));
    *ptr1 = 0;

    for (int i = 1; i < SIZE; i++) {
        *(ptr1 + i) = (rand() % 256) - 128;
    }

    printf("Original: [");
    for (int i = 0; i < SIZE; i++) {
        if (i > 0) printf(", ");
        printf("%d", *(ptr1 + i));
    }
    printf("]\n");

    for (int i = 0; i < SIZE; i++) {
        *(ptr2 + i) = *(ptr1 + (SIZE - 1 - i)); 
    }


    printf("Reversed array - pointers: [");
    for (int i = 0; i < SIZE; i++) {
        if (i > 0) printf(", ");
        printf("%d", *(ptr2 + i));  
    }
    printf("]\n");


    printf("Reversed array - arrays: [");
    for (int i = 0; i < SIZE; i++) {
        if (i > 0) printf(", ");
        printf("%d", arr2[i]); 
    }
    printf("]\n");

    return 0;
}
