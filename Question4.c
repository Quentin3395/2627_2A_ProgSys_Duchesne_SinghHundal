#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

#define BUFSIZE 128
#define EXIT_CMD "exit"
#define END_MSG "Bye bye\n"

int main(void) {
    char commande[BUFSIZE];
    const char msg[] = "Bienvenue dans le Shell ENSEA:\n Pour quitter, tapez 'exit' \n: ";
    char prompt[BUFSIZE] = "enseash>"; //buffer instead of const char so we can modify the prompt
    pid_t pid;
    int status;
    ssize_t n;
    char * end_status;

    write(STDOUT_FILENO, msg, sizeof(msg)-1);

    while (1) {

        write(STDOUT_FILENO, prompt, strnlen(prompt, BUFSIZE)); //use strnlen because the prompt length changes now
        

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

        pid = fork();
        if (pid == 0) {
            execlp(commande, commande, (char *) NULL);
            exit(EXIT_FAILURE);
        } else {
            wait(&status);
            if (WIFEXITED(status)){ //check if the child process ended normally
                snprintf(prompt, BUFSIZE, "enseash [exit:%d] %% ", WEXITSTATUS(status)); // update prompt with the exit code

                }else if (WIFSIGNALED(status)){ // check if the child process was killed by a signal
                    snprintf(prompt, BUFSIZE, "enseash [sign:%d] %% ", WTERMSIG(status)); //update prompt with the signal number

            }
        }
        
        
        
    }

    return EXIT_SUCCESS;
}
