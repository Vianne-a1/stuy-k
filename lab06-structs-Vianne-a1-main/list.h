#ifndef LIST_H
#define LIST_H
#include "node.h"


void print_list(struct node* list);

struct node* insert_front(struct node* list, const char* title, int year, float rating);

struct node* free_list(struct node* list);

struct node* remove_node_by_index(struct node* list, int index);

#endif
