// Phase 1

// Design a program that uses unnamed pipes to facilitate two-way parent/child process communication.

// Hint: In order to facilitate 2 way communication, you will need 2 pipes.

//     Parent
//         constantly prompts a user for input
//         sends that input to child
//         waits for a response
//         displays the response to the user
//     Child
//         Get input from parent
//         "processes" the input. process could be any of a number of string processes (all caps, all lower, reverse, rot13, etc. ).
//         Send the processsed string back to the parent.

// Phase 2
// Add the following features to your lab:

//     Use one named pipe (create in the same directory) for child processes to communicate back with the parent.
//     Instead of 1 child, spawn 2-4 child processes randomly, give each their own unnammed pipe to receive messages from the parent.
//     You may wish to create a "childID" variable that helps you know which pipe to use
//     The parent will send all 4 processes the same input text.
//     Each process will sleep a random amount of time 1-4 seconds
//     You should use the system call usleep() which uses microseconds instead of seconds.
//     After sleeping the child processes will process the string and send the pid of the child process + the processed string back to the parent using the named pipe.
//     You should use one write command to send all the data to avoid collisions with the other child processes.
//     The parent will then print the PID and the processed string for each child
//     The parent loops and asks for more input, use ctrl-c to exit.
//     Note: There is no reason to use a named pipe here except to learn to used named pipes.
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 100
#define MAX_CHILDREN 4
#define NAMED_PIPE "parent_pipe"

int parent_to_child[MAX_CHILDREN][2];
pid_t children[MAX_CHILDREN];
int num_children = 0;
int named_pipe_fd = -1;

// Utility functions for string processing
void to_uppercase(char *str) {
    while (*str) {
        *str = toupper((unsigned char) *str);
        str++;
    }
}

void to_lowercase(char *str) {
    while (*str) {
        *str = tolower((unsigned char) *str);
        str++;
    }
}

void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

void rot13(char *str) {
    while (*str) {
        if (isalpha((unsigned char) *str)) {
            char offset = islower((unsigned char) *str) ? 'a' : 'A';
            *str = ((*str - offset + 13) % 26) + offset;
        }
        str++;
    }
}

// Signal handler for cleanup
void cleanup(int signum) {
    for (int i = 0; i < num_children; i++) {
        kill(children[i], SIGTERM);
    }
    if (named_pipe_fd != -1) close(named_pipe_fd);
    unlink(NAMED_PIPE);
    printf("\nExiting program.\n");
    exit(EXIT_SUCCESS);
}

int main() {
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE + 50];
    int i;

    signal(SIGINT, cleanup);

    srand(time(NULL));

    if (mkfifo(NAMED_PIPE, 0666) == -1) {
        perror("mkfifo");
        exit(EXIT_FAILURE);
    }

    num_children = rand() % 3 + 2; // Randomly choose between 2 and 4 children
    printf("Spawning %d worker threads.\n", num_children);

    for (i = 0; i < num_children; i++) {
        if (pipe(parent_to_child[i]) == -1) {
            perror("pipe");
            exit(EXIT_FAILURE);
        }

        if ((children[i] = fork()) == -1) {
            perror("fork");
            exit(EXIT_FAILURE);
        }

        if (children[i] == 0) { // Child process
            close(parent_to_child[i][1]);

            int child_named_pipe_fd = open(NAMED_PIPE, O_WRONLY);
            if (child_named_pipe_fd == -1) {
                perror("open (child)");
                exit(EXIT_FAILURE);
            }

            srand(getpid()); // Seed random generator uniquely for each child

            while (1) {
                read(parent_to_child[i][0], buffer, BUFFER_SIZE);

                int sleep_time = rand() % 4000000;
                printf("(%d) sleeping for %.6f seconds\n", getpid(), sleep_time / 1000000.0);
                usleep(sleep_time);

                // Randomly choose a processing function
                int choice = rand() % 4;
                switch (choice) {
                    case 0:
                        to_uppercase(buffer);
                        break;
                    case 1:
                        to_lowercase(buffer);
                        break;
                    case 2:
                        reverse_string(buffer);
                        break;
                    case 3:
                        rot13(buffer);
                        break;
                }

                snprintf(response, sizeof(response), "PID %d: %s", getpid(), buffer);
                write(child_named_pipe_fd, response, strlen(response) + 1);
            }

            close(parent_to_child[i][0]);
            close(child_named_pipe_fd);
            exit(EXIT_SUCCESS);
        } else {
            close(parent_to_child[i][0]);
        }
    }

    named_pipe_fd = open(NAMED_PIPE, O_RDONLY);
    if (named_pipe_fd == -1) {
        perror("open (parent)");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("User Control Program (%d) enter a line: ", getpid());
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = 0;

        if (strcmp(buffer, "exit") == 0) {
            break;
        }

        for (i = 0; i < num_children; i++) {
            write(parent_to_child[i][1], buffer, strlen(buffer) + 1);
        }

        for (i = 0; i < num_children; i++) {
            read(named_pipe_fd, response, sizeof(response));
            printf("result %d: %s\n", i, response);
        }
    }

    cleanup(0);
    return 0;
}
