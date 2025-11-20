#ifndef SEMAPHORE_H
#define SEMAPHORE_H

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

// Keys and file names
#define SHM_KEY 1234
#define SEM_KEY 5678
#define STORY_FILE "story.txt"

// Semaphore operations
extern struct sembuf lock;
extern struct sembuf unlock;

// Function prototypes
void create_resources();
void remove_resources();
void view_story();
void write_story();

#endif // SEMAPHORE_H
	
