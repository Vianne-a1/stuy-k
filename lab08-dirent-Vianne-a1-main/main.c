#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <errno.h>
#include "dir.h"



int main(int argc, char *argv[]) {
    const char *targetDir = (argc > 1) ? argv[1] : "./";

    if (targetDir[strlen(targetDir) - 1] != '/') {
        char temp[1024];
        snprintf(temp, sizeof(temp), "%s/", targetDir);
        targetDir = temp;
    }

    display_directory_stats(targetDir);
    return 0;
}

	