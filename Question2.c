
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <time.h>



int main(){
    char commande[100];
    const char msg[]="Bienvenue dans le microshell:\n Pour quitter, tapez 'exit' \n: ";
    const char prompt[]="enseash>";
    pid_t pid;
    int status;
    int n;
    write(1, msg , sizeof(msg)-1);
    while(1){
        
        write(1, prompt , sizeof(prompt)-1);
        
        
        n=read(0, commande, sizeof(commande));
        
        if  (strncmp(commande,"exit",4)== 0){
        // Process the command
            break;
        }
        if (commande[n - 1] == '\n') {
            commande[n - 1] = '\0'; 
        }
        else commande[n] = '\0';
        pid=fork();
        if(pid !=0){
            wait(&status);
        }

        else{
            execlp(commande,commande,(char*) NULL);
            exit(EXIT_FAILURE);
            perror("Command not found");
        }
            
        
    }
    return 0;
}