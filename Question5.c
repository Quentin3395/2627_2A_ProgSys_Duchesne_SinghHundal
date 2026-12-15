#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <time.h>

#define BUFSIZE 128
#define EXIT_CMD "exit"
#define END_MSG "Bye bye\n"


                

int main(void) {
    char commande[BUFSIZE];
    const char msg[] = "Bienvenue dans le Shell ENSEA:\n Pour quitter, tapez 'exit' \n: ";
    char prompt[BUFSIZE] = "enseash>";
    pid_t pid;
    int status;
    ssize_t n;
    char * end_status;
    struct timespec start, end; //structures to store start and end time
    double time_elapsed;

    write(STDOUT_FILENO, msg, sizeof(msg)-1);

    while (1) {
        write(STDOUT_FILENO, prompt, strnlen(prompt, BUFSIZE));
        n = read(STDIN_FILENO, commande, sizeof(commande)-1);
        if (strncmp(commande, EXIT_CMD, sizeof(EXIT_CMD)-1) == 0 || n==0) {
            write(STDOUT_FILENO, END_MSG, sizeof(END_MSG)-1);
            break;
        }
        if (commande[n - 1] == '\n') {
            commande[n - 1] = '\0';
        } 
        else {
            commande[n] = '\0';
        }
        
        clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &start);// start of the function in order to compute time_elapsed
           
        pid = fork();
        if (pid == 0) {
             execlp(commande, commande, (char *) NULL);
            exit(EXIT_FAILURE);
        } else {
            wait(&status);
            clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &end) ; //get the end time when the child finishes
            
            if (WIFEXITED(status)){
                double time_elapsed = (end.tv_nsec - start.tv_nsec) / 1.0e6; //convert elapsed time to milliseconds
                snprintf(prompt, BUFSIZE, "enseash [exit:%d|%f ms] %% ", WEXITSTATUS(status),time_elapsed); // add execution time to the prompt


                }else if (WIFSIGNALED(status)){
                    snprintf(prompt, BUFSIZE, "enseash [sign:%d] %% ", WTERMSIG(status));

            }
        }
        
        
        
    }

    return EXIT_SUCCESS;
}
