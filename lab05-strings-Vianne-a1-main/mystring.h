#ifndef MYSTRINGS_H
#define MYSTRINGS_H

// strlen: returns the length of the string
int mystrlen(char *s);

// strcpy: copies the source string to destination
char* mystrcpy(char* dest, char* src);

// strncpy: copies the first n characters from source to destination
char* mystrncpy(char *dest, char *source, int n);

// strcat: concatenates the source string to destination string
char* mystrcat(char *dest, char *source);

// strncat: concatenates the first n characters of source to destination
char* mystrncat(char *dest, char *source, int n);

// strcmp: compares two strings lexicographically
int mystrcmp(char *s1, char *s2);

// strchr: locates the first occurrence of a character in a string
char* mystrchr(char *s, char c);

#endif // MYSTRINGS_H
