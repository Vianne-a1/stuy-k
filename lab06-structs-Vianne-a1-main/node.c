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

// mystruct.c

#include "node.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print(struct node* m) {
    if (m != NULL) {
        printf("%s (%d) %.1f\n", m->name, m->year, m->rating);
    }
}

struct node* createmovie(const char* name, int year, float rating) {
    struct node* m = (struct node*) malloc(sizeof(struct node)); 
    if (m == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    
    strncpy(m->name, name, 50);
    m->year = year;
    m->rating = rating;
    m->next = NULL;  // Initialize next as NULL
    return m;
}



/* Write a simple linked list library + program.

    Your labs should always be compileable via compile and run targets of your makefile
    Rename your myStruct.c/.h from the previous instructions to node.c/.h
    Change your struct name to struct node
    Add a new element to the struct: A pointer to a struct of the same type (the next node).
    Write several list functions outlined below. They should be in a list.c/.h library. You must have a separate c file used for your main function and testing.
    Your main should print a series of tests for these various functions. This should be enough to convince yourself (and me) that the functions work correctly*. I would advise you to test removing first, last and middle elements, multiple times in case one of these cases breaks future functionality.
    *Correctly does not include: warnings or segementation faults.

Here's an example of how a struct could have a pointer to the same type inside of it:

struct user_node {
  int id;
  char name[200];
  struct user_node *next;
  };

Teacher Testing

I will create a driver main program, that includes your list.h and node.h then uses the functions. If this does not work, you will not recieve credit.
Create the following functions:

    void print_list(struct node * list)
        Should take a pointer to a node struct and print out all of the data in the list, one element per newline. Prefix each line with the index of the element e.g.

        [0]Star Wars: Episode IV - A New Hope (1977) 8.6
        [1]Alien (1979) 8.5
        [2]The Matrix (1999) 8.7
        [3]Inception (2010) 8.8
        [4]Interstellar (2014) 8.7

        You should call your print() function from your node class. Modify it a little so that the formatting is the same as the example: "The Matrix (1999) 8.7" or "TITLE (YEAR) SCORE" with spaces between them.
    struct node * insert_front(struct node * list, char* title, int year, double rating)
        Should take a pointer to the existing list and create a new node and put it at the beginning of the list.
        The second argument will be an char* that contains a string that should be copied into your node.
        The numerical parameters should also be copied into your node.
        Returns a pointer to the beginning of the list.
    struct node * free_list(struct node * list)
        Should take a pointer to a list as a parameter and then go through the entire list freeing each node and return a pointer to the beginning of the list (which should be NULL by then).
    struct node * remove_node_by_index(struct node * list, int index)
        Remove the node in the index position, from the list pointed to by front. Assume this list starts at index zero.
        A node that is removed must be free'd
        If index is negative or index >= the length of the list, nothing is changed. (This includes when the list is empty)
        Returns a pointer to the beginning of the list.

Sample Usage

struct node * movies = NULL;
movies = insert_front(movies, "Pulp Fiction", 1994, 9.0);
movies = insert_front(movies, "Battlefield Earth", 2000, 2.5);
print_list(movies);
movies = free_list(movies);*/