#include "random.h"
#include <stdio.h>
#include <fcntl.h> // for open()
#include <unistd.h> // for read()


int random_int() {
    int random_value;
    int fd = open("/dev/urandom", O_RDONLY);
    if (fd == -1) {
        perror("Error opening /dev/urandom");
        return -1;
    }
    
    if (read(fd, &random_value, sizeof(random_value)) != sizeof(random_value)) {
        perror("Error reading random value");
        close(fd);
        return -1;
    }
    
    close(fd);
    return random_value;
}



void write_to_file() {
    int fd = open("arraydata.dat", O_WRONLY | O_CREAT, 0644);
    if (fd == -1) {
        perror("Error opening arraydata.dat");
        return;
    }

    int x = random_int();
    int y = random_int();
    int array[8];
    
    for (int i = 0; i < 8; i++) {
        array[i] = random_int();
    }


    printf("x: %d\ny: %d\n", x, y);
    printf("Generating random numbers:\n");
    for (int i = 0; i < 8; i++) {
        printf("Ary[%d]:%d \n", i, array[i]);
    }
    printf("Writing numbers to file...\n");


    write(fd, &x, sizeof(x));
    write(fd, &y, sizeof(y));
    write(fd, array, sizeof(array));

    close(fd);
}

void read_from_file() {
    int fd = open("arraydata.dat", O_RDONLY);
    if (fd == -1) {
        perror("Error opening arraydata.dat");
        return;
    }


    int x, y;
    int array[8];

    read(fd, &x, sizeof(x));
    read(fd, &y, sizeof(y));
    read(fd, array, sizeof(array));

printf("Reading numbers from file...\n");
    printf("x: %d\ny: %d\n", x, y);
    printf("Array: \n");
    for (int i = 0; i < 8; i++) {
        printf("ary[%d]: %d\n", i,array[i]);
    }
    printf("\n");

    close(fd);
}
