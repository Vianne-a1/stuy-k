/* 
    Create a makefile with compile and run targets.
    Create a mystruct.c and mystruct.h file for your struct methods, and a separate main.c file for your main. (This should be default style behavior for all of your projects).
    Create a struct movie that has 3 data members, int, float, and a string. (Use a char[] NOT char* for this string.)
    Let us put in Strings that are the names of movies. The int can be the year released, double can be the average rating of that movie out of 10.
    Write a function that print(struct movie m) that prints your struct in a single line.
    Write a function that createmovie(...) creates a new struct in heap memory and returns its address. It should have paramaters appropriate to your struct.
    Write your main function that:
        Create an array of 4 pointers to your struct.
        Populate it with randomized data using your creating method.
        Print your data in a reasonable way (one element per line)

hint: You may need to make an array of strings so you can choose one randomly see note below.

char arr[3][10] = {"abc", "abcd", "abcde"};
printf("String array Elements are:\n");
for (int i = 0; i < 3; i++)
{
  printf("%s\n", arr[i]);
}*/
// mystruct.h

#ifndef NODE_H
#define NODE_H

struct node {
    char name[50];      
    int year;           
    float rating;    
    struct node* next; 
};


struct node* createmovie(const char* name, int year, float rating);


void print(struct node* m);

#endif
