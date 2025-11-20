/* Write a program that will gather various information about a directory.

This will use your args parsing , as well as your ability to use dirent and stat().
Functionality:

By default the target is the current directory ("./")

    list all the files in the directory
    specify which files are directories (if any)
    show the total size of all the regular files the directory. Do NOT include the size of folders (they show as 4096bytes). You can use du -h -d 1 to see the total size of the current directory including all subdirectories.
        note that you do not need to recursively go through any subdirectories to find their size for this part (unless you want to, but that is not a simple task)
    As always you should have compile and run targets in your makefile

Possible enhancements:

    Recursively traverse sub directories and calculate the size of the files in those subdirectories. Display the current directory total, AND the total including all sub directories (do not traverse . or .. ) .
    Print out the size in a more readable format (like using KB, MB, GB for -byte prefixes)
    Make it look more like ls -l by including permissions

User Input:

After you complete the above portion your program should handle user input as follows:

    If a command line argument is entered, use that as the directory to scan, otherwise use "./"

    If the argument does not have a trailing / you may wish to add one.
    if an invalid directory is entered or you do not have permission, print a reasonable error message. (hint: you must use errno)

    In your makefile you can use $(ARGS) to represent your command line arguments. So:

    If your recipe says: ./a.out $(ARGS)

    Then you call make as follows: make run ARGS="PATH_GOES_HERE"

    Make would then run: ./a.out PATH_GOES_HERE

Testing:

Make a few different directories with some files in them.

Your make run should work on the current directory, which should be the same as make run ARGS="./"

You should test many different cases for the path: make run ARGS="folder1/" , make run ARGS="../folder3/" , and make run ARGS="folder1/folder2/" */


#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>
#include <errno.h>

void print_permissions(mode_t mode) {
    printf( (S_ISDIR(mode)) ? "d" : "-");
    printf( (mode & S_IRUSR) ? "r" : "-");
    printf( (mode & S_IWUSR) ? "w" : "-");
    printf( (mode & S_IXUSR) ? "x" : "-");
    printf( (mode & S_IRGRP) ? "r" : "-");
    printf( (mode & S_IWGRP) ? "w" : "-");
    printf( (mode & S_IXGRP) ? "x" : "-");
    printf( (mode & S_IROTH) ? "r" : "-");
    printf( (mode & S_IWOTH) ? "w" : "-");
    printf( (mode & S_IXOTH) ? "x" : "-");
}

void display_directory_stats(const char *dir_path) {
    DIR *dir;
    struct dirent *entry;
    struct stat file_stat;
    long total_size = 0;

    // Open the directory
    if ((dir = opendir(dir_path)) == NULL) {
        perror("Unable to open directory");
        return;
    }

    printf("Statistics for directory: %s\n", dir_path);
    printf("Directories:\n");

    // First pass: list directories and files
    while ((entry = readdir(dir)) != NULL) {
        char path[1024];
        snprintf(path, sizeof(path), "%s/%s", dir_path, entry->d_name);

        if (stat(path, &file_stat) == -1) {
            perror("stat");
            continue;
        }

        if (S_ISDIR(file_stat.st_mode)) {
            printf(" %s\n", entry->d_name);
        } else if (S_ISREG(file_stat.st_mode)) {
            total_size += file_stat.st_size;
        }
    }

    // Rewind directory stream for second pass
    rewinddir(dir);
    printf("Regular files:\n");

    // Second pass: list regular files with permissions
    while ((entry = readdir(dir)) != NULL) {
        char path[1024];
        snprintf(path, sizeof(path), "%s/%s", dir_path, entry->d_name);

        if (stat(path, &file_stat) == -1) {
            perror("stat");
            continue;
        }

        if (S_ISREG(file_stat.st_mode)) {
            print_permissions(file_stat.st_mode);
            printf(" %s\n", entry->d_name);
        }
    }

    // Close directory
    closedir(dir);

    printf("Total Directory Size: %ld Bytes\n", total_size);
}



	
