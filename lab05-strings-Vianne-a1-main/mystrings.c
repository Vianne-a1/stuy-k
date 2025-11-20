#include <stdio.h>
#include <stdlib.h>

// strlen: int mystrlen( char *s )
int mystrlen(char *s) {
    int x = 0;
    while (s[x] != 0) {
        x++;
    }
    return x;
}

// strcpy: char * mystrcpy( char *dest, char *source )
char* mystrcpy(char* dest, char* src) {
    dest = malloc(mystrlen(src) + 1);  
    if (dest == NULL) {
        return NULL;  
    }
    char* orig = dest; 
    while (*src) {     
        *dest = *src;   
        dest++;
        src++;
    }
    *dest = '\0';      
    return orig;        
}


// strncpy: char * mystrncpy( char *dest, char *source, int n )
char* mystrncpy(char *dest, char *source, int n) {
    int i;
    for (i = 0; i < n && source[i] != '\0'; i++) {
        dest[i] = source[i];
    }
    for (; i < n; i++) {
        dest[i] = '\0';
    }
    return dest;
}

// strcat: char * mystrcat( char *dest, char *source )
char* mystrcat(char *dest, char *source) {
    int i = 0, j = 0;
    
    while (dest[i] != '\0') {
        i++;
    }
    
    while (source[j] != '\0') {
        dest[i] = source[j];
        i++;
        j++;
    }
    dest[i] = '\0'; 
    return dest;
}

// strncat: char * mystrncat( char *dest, char *source, int n )
char* mystrncat(char *dest, char *source, int n) {
    int i = 0, j = 0;

    while (dest[i] != '\0') {
        i++;
    }

    while (source[j] != '\0' && j < n) {
        dest[i] = source[j];
        i++;
        j++;
    }
    dest[i] = '\0'; 
    return dest;
}

// strcmp: int mystrcmp( char *s1, char *s2 ). Your version does not need to return the same exact value as the system version, as long as it returns -, + or 0 when it should.
int mystrcmp(char *s1, char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
   
    if (*s1 < *s2) {
        return -1;
    } else if (*s1 > *s2) {
        return 1;
    } else {
        return 0;
    }
}


// strchr: char * mystrchr( char *s, char c )
char* mystrchr(char *s, char c) {
    while (*s) {
        if (*s == c) {
            return s; 
        }
        s++;
    }
    if (c == '\0') {
        return s; 
    }
    return NULL; 
}

