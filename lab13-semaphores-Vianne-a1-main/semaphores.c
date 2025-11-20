/*

You're going to write a game where each program adds on a new line to a story, but they can only see the one previous line!

It will use a semaphore to control access to a file and shared memory.

Before doing any of this check out the notes page for information on using semaphores in c. At the bottom are full code snippets that demonstrate the usage. I will add some sample programs that use shared memory and semaphores.

You will need 2 programs, one to create/monitor/remove the file (stores a story), shared memory (stores the size of the last line added.) and a semaphore (to block write access), and one to use those structures to implement the telephone style game:

Both programs should be compiled with the compile target of your makefile.

Note: Only one program should be able to modify the resources at a given time. This includes creating and writing, but not reading!
Control program:

The control program should be run with a make target "control" (make control ARGS=??? e.g. make control ARGS=create)

create

    Should make the shared memory segment (one integer), semaphore and file called story.txt (open the file with the truncate flag to erase any prior data.)
    Set any values that are needed.

remove

    Remove the shared memory and the semaphore
    Display the full contents of the story.

view

    Display the full contents of the story.

The writing program:

Your program will allow multiple people to collaborate on a story, BUT the intent is that you can only see one previous entry when adding new text.

    Should be run with a make target write. ( make write )
    Will attempt to access the resources using the semaphore.
    Display a message indicating that it attempting to open the resource. This means there will be some message prior to the program blocking.
    Once it gains access to the resources it should:
        Finds the size of the last line added by looking at the value in the shared memory. If the size is 0, then you are the first person.
        Display the last line added to the file (seek using the size).
        Prompt the use for the next line to be added to the story.
        Read the user input from stdin
        Once a new line of input is read, it should write that message to the file and write the size to the shared memory .
        After completing these steps you release the semaphore, and end the write program.
      

*/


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
struct sembuf lock = {0, -1, 0};
struct sembuf unlock = {0, 1, 0};

// Create shared memory, semaphore, and story file
void create_resources() {
    // Create shared memory
    int shm_id = shmget(SHM_KEY, sizeof(int), IPC_CREAT | 0666);
    if (shm_id == -1) {
        perror("Failed to create shared memory");
        exit(1);
    }

    // Initialize shared memory
    int *shm_ptr = (int *)shmat(shm_id, NULL, 0);
    if (shm_ptr == (void *)-1) {
        perror("Failed to attach shared memory");
        exit(1);
    }
    *shm_ptr = 0; // Initial size is 0
    shmdt(shm_ptr);

    // Create semaphore
    int sem_id = semget(SEM_KEY, 1, IPC_CREAT | 0666);
    if (sem_id == -1) {
        perror("Failed to create semaphore");
        exit(1);
    }
    semctl(sem_id, 0, SETVAL, 1);

    // Create story file
    int fd = open(STORY_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd == -1) {
        perror("Failed to create story file");
        exit(1);
    }
    close(fd);

    printf("Resources created successfully.\n");
}

// Remove shared memory, semaphore, and display the story
void remove_resources() {
    // Remove shared memory
    int shm_id = shmget(SHM_KEY, sizeof(int), 0666);
    if (shm_id != -1) {
        shmctl(shm_id, IPC_RMID, NULL);
    }

    // Remove semaphore
    int sem_id = semget(SEM_KEY, 1, 0666);
    if (sem_id != -1) {
        semctl(sem_id, 0, IPC_RMID);
    }

    // Display and remove story file
    FILE *file = fopen(STORY_FILE, "r");
    if (file) {
        char buffer[1024];
        printf("Story contents:\n");
        while (fgets(buffer, sizeof(buffer), file)) {
            printf("%s", buffer);
        }
        fclose(file);
        remove(STORY_FILE);
    }

    printf("Resources removed successfully.\n");
}

// View the story
void view_story() {
    FILE *file = fopen(STORY_FILE, "r");
    if (!file) {
        perror("Failed to open story file");
        return;
    }

    char buffer[1024];
    printf("Story contents:\n");
    while (fgets(buffer, sizeof(buffer), file)) {
        printf("%s", buffer);
    }
    fclose(file);
}

// Write a new line to the story
void write_story() {
    int sem_id = semget(SEM_KEY, 1, 0666);
    if (sem_id == -1) {
        perror("Failed to get semaphore");
        exit(1);
    }

    int shm_id = shmget(SHM_KEY, sizeof(int), 0666);
    if (shm_id == -1) {
        perror("Failed to get shared memory");
        exit(1);
    }

    int *shm_ptr = (int *)shmat(shm_id, NULL, 0);
    if (shm_ptr == (void *)-1) {
        perror("Failed to attach shared memory");
        exit(1);
    }

    printf("Attempting to access resources...\n");

    semop(sem_id, &lock, 1);

    int last_line_size = *shm_ptr;

    // Open story file
    FILE *file = fopen(STORY_FILE, "r+");
    if (!file) {
        perror("Failed to open story file");
        semop(sem_id, &unlock, 1);
        exit(1);
    }

    if (last_line_size > 0) {
        fseek(file, -last_line_size, SEEK_END);
        char last_line[1024];
        fgets(last_line, sizeof(last_line), file);
        printf("Last line: %s", last_line);
    } else {
        printf("You are the first contributor!\n");
    }

    // Prompt user for input
    printf("Enter the next line of the story: ");
    char new_line[1024];
    fgets(new_line, sizeof(new_line), stdin);

    // Write to file
    fseek(file, 0, SEEK_END);
    fprintf(file, "%s", new_line);

    // Update shared memory
    *shm_ptr = strlen(new_line);

    fclose(file);

    // Unlock semaphore
    semop(sem_id, &unlock, 1);

    printf("Your line has been added to the story.\n");
}


int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <create|remove|view|write>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "create") == 0) {
        create_resources();
    } else if (strcmp(argv[1], "remove") == 0) {
        remove_resources();
    } else if (strcmp(argv[1], "view") == 0) {
        view_story();
    } else if (strcmp(argv[1], "write") == 0) {
        write_story();
    } else {
        printf("Invalid argument.\n");
    }

    return 0;
}
