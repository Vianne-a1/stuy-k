#include "list.h"
#include <stdio.h>
#include <stdlib.h>

void print_list(struct node* list) {
    int index = 0;
    struct node* current = list;
    while (current != NULL) {
        printf("[%d] ", index);
        print(current);
        current = current->next;
        index++;
    }
}

struct node* insert_front(struct node* list, const char* title, int year, float rating) {
    struct node* new_node = createmovie(title, year, rating);
    new_node->next = list;  // Point the new node to the existing list
    return new_node;        // Return new node as the new head of the list
}

struct node* free_list(struct node* list) {
    struct node* current = list;
    struct node* next_node;
    while (current != NULL) {
        next_node = current->next;
        free(current);
        current = next_node;
    }
    return NULL;  // Return NULL as the list is now empty
}

struct node* remove_node_by_index(struct node* list, int index) {
    if (index < 0 || list == NULL) return list;

    if (index == 0) {
        struct node* new_head = list->next;
        free(list);
        return new_head;
    }

    struct node* current = list;
    for (int i = 0; current != NULL && i < index - 1; i++) {
        current = current->next;
    }

    if (current == NULL || current->next == NULL) return list;  // Index out of bounds

    struct node* node_to_remove = current->next;
    current->next = node_to_remove->next;
    free(node_to_remove);
    return list;
}
