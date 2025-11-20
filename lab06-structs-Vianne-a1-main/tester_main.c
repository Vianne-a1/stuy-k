#include "list.h"
#include <stdio.h>

int main() {

        struct node * movies = NULL;
movies = insert_front(movies, "Pulp Fiction", 1994, 9.0);
movies = insert_front(movies, "Battlefield Earth", 2000, 2.5);
print_list(movies);


    movies = insert_front(movies, "1", 2011, 8.8);
    movies = insert_front(movies, "2", 2121, 8.7);
    movies = insert_front(movies, "3", 2121, 8.5);
    movies = insert_front(movies, "4", 4234, 8.6);

    print_list(movies);

    movies = remove_node_by_index(movies, 1);
    printf("\nAfter removing the second movie:\n");
    print_list(movies);

    movies = free_list(movies);

    return 0;

}
