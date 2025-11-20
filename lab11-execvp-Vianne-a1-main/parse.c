
#include <stdio.h>
#include <string.h>
#include <unistd.h> 
#include "parse.h"  


void parse_args(char *line, char **arg_ary) {
    int i = 0;
    char *token;

    while ((token = strsep(&line, " ")) != NULL) {
        arg_ary[i++] = token;
    }


    arg_ary[i] = NULL;
}

int main() {
    char *args[16];        
    char line[] = "ls -l";  

    parse_args(line, args);

    printf("Parsed arguments:\n");
    for (int i = 0; args[i] != NULL; i++) {
        printf("args[%d]: %s\n", i, args[i]);
    }

    printf("Executing command...\n");
    execvp(args[0], args);

    perror("execvp failed");
    return 1;
}
