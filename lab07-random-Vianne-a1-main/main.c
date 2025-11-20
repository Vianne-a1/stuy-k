#include "random.h"
#include <stdio.h>
#include <string.h>

int perform_read() {
    read_from_file();
    return 0;
}

int perform_write() {
    write_to_file();
    return 0;
}

int main(int argc, char *xyz[]) {
    if (argc != 2) {
        printf("Usage: %s <write|read>\n", xyz[0]);
        return 1;
    }

    if (strcmp(xyz[1], "write") == 0) {
        perform_write();
    } else if (strcmp(xyz[1], "read") == 0) {
        perform_read();
    } else {
        printf("Invalid argument. Use 'write' or 'read'.\n");
        return 1;
    }

    return 0;
}
