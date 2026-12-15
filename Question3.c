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
    const char prompt[] = "enseash>";
    pid_t pid;
    int status;
    ssize_t n;

    write(STDOUT_FILENO, msg, sizeof(msg)-1);

    while (1) {
        write(STDOUT_FILENO, prompt, sizeof(prompt)-1);

        n = read(STDIN_FILENO, commande, sizeof(commande)-1);

        if (strncmp(commande, EXIT_CMD, sizeof(EXIT_CMD)-1) == 0 || n==0) {// if the user write exit or enter CTRL+D which is equivalent to n==0
            write(STDOUT_FILENO, END_MSG, sizeof(END_MSG)-1);// when exiting we afficher a message
            break;
        }
        
        if (commande[n - 1] == '\n') {//Replace the  character ('\n') with '\0' to form a valid C string
            commande[n - 1] = '\0';
        } 
        
        else {
            commande[n] = '\0';
        }

        pid = fork();
        if (pid == 0) {
            // Child process has began
            execlp(commande, commande, (char *) NULL);
            exit(EXIT_FAILURE);
        } else {
            wait(&status);//Parent process is waiting for the child to finish
        }
    }

    return EXIT_SUCCESS;
}
