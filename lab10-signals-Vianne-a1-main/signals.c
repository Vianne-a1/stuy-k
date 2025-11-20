/* 
    Runs constantly inside a forever while loop.
    Print out the process' PID inside the loop "My PID is : XXX".
    Use the sleep(1) function to have the program wait 1 second between inner loop iterations.
    Catch the following signals
        SIGINT

            Print to stdout "Process with PID: XXX Exiting due to SIGINT" replacing XXX with the actual process id.
            Append the above message to a file output.txt, one message per line. The file should be created if it doesn't exist, or append new lines if it does. (See the notes on sprintf to format a string in memory like you do with printf).
            Exit your program with a 0 exit code.

        SIGQUIT
            Print out the PID and Parent PID in the format: "PPID: XXX , PID: YYY" replacing XXX and YYY with the correct ID values.
            DO NOT cause the program to exit.
    Include a makefile with a run and compile target.
    I will make compile and then make run. I will then use the kill command (or ctrl-c and ctrl-\) to send the signals to your program.

Sample run:

$make compile
$make run
PID is : 10432
PID is : 10432
PID is : 10432
^-\ (sigquit)
PPID: 10401 , PID: 10432
PID is : 10432
PID is : 10432
^-c (sigint)
Process with PID: 10432 Exiting due to SIGINT
$cat output.txt
Process with PID: 10432 Exiting due to SIGINT
$
 

Please test your programs on a clean clone of your repo. The number of mistakes due to this last time was astoundingly high.
sprintf - print to a string buffer. This is used to format a string as if you were printing it. It is useful if you want to print the string, and do something else with it (like write it to a file also).

int sprintf(char *str, const char *string,...);
Return value:

If successful, it returns the total number of characters written excluding null-character appended in the string.

In case of failure a negative number is returned .

char buffer[100];
float pi = 3.14159;
int bytes = sprintf(buffer, "The value of pi is %.2f.", pi);
//check your bytes for negative
printf("%s\n", buffer);
*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>


void handle_signal(int signo);


FILE *fptr;

int main() {
    signal(SIGINT, handle_signal);
    signal(SIGQUIT, handle_signal);

    fptr = fopen("output.txt", "a");
    if (fptr == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    printf("My PID is: %d\n", getpid());

    while (1) {
        printf("PID is: %d\n", getpid());
        sleep(1);
    }

    fclose(fptr);
    return 0;
}


void handle_signal(int signo) {
    char buffer[100];
    pid_t pid = getpid();
    pid_t ppid = getppid();

    if (signo == SIGINT) {
        sprintf(buffer, "Process with PID: %d Exiting due to SIGINT\n", pid);
        printf("%s", buffer);
        fprintf(fptr, "%s", buffer);
        fclose(fptr);
        exit(0);
    } else if (signo == SIGQUIT) {
        printf("PPID: %d , PID: %d\n", ppid, pid);
    }
}


