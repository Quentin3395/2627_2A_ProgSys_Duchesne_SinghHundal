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

// split the command string into an array of arguments
void comple_comm(char *commande, char ** args) {
   int i = 0;

    char *token = strtok(commande, " ");// get the first word of commande separated by spaces
    while (token != NULL && i<BUFSIZE-1) { //store each argument in args until there is no more word
        args[i] = token;
        i++;
        token = strtok(NULL, " "); //get the next argument
    }
    args[i] = NULL; //execvp needs NULL at the end of the array
}


int main() {
    char commande[BUFSIZE];
    const char msg[] = "Bienvenue dans le Shell ENSEA:\n Pour quitter, tapez 'exit' \n: ";
    char prompt[BUFSIZE] = "enseash>";
    pid_t pid;
    int status;
    ssize_t n;
    char * end_status;
    struct timespec start, end;
    double time_elapsed;
    char *args[BUFSIZE];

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

        comple_comm(commande, args);
        if (args[0] == NULL) { //if user only pressed enter, skip and show prompt again
            continue;
        }
        clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &start);
           
        pid = fork();
        if (pid == 0) {
            
            execvp(args[0], args); //execute the command with its arguments
            exit(EXIT_FAILURE);
        } else {
            wait(&status);
            clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &end) ;
            if (WIFEXITED(status)){
                double time_elapsed = (end.tv_nsec - start.tv_nsec) / 1.0e6;
                snprintf(prompt, BUFSIZE, "enseash [exit:%d|%f ms] %% ", WEXITSTATUS(status),time_elapsed);


                }else if (WIFSIGNALED(status)){
                    snprintf(prompt, BUFSIZE, "enseash [sign:%d] %% ", WTERMSIG(status));

            }
        }
        
        
        
    }

    return EXIT_SUCCESS;
}
