
#include <string.h>
#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

#define BUFSIZE 128
#define EXIT_CMD "exit"

int main(){
    char commande[BUFSIZE];
    const char msg[]="Bienvenue dans le Shell ENSEA:\n Pour quitter, tapez 'exit' \n: ";
    const char prompt[]="enseash>";
    write(STDOUT_FILENO, msg , sizeof(msg)-1);
    while(1){
        write(STDOUT_FILENO, prompt , sizeof(prompt)-1);//stdouFileno=1 so the prompt will be written on the terminal
        read(STDIN_FILENO,commande, sizeof(commande));//STDIN_FILENO=0 commande will contain what the users type in the terminal
    if  (strncmp(commande,EXIT_CMD,sizeof(EXIT_CMD)-1)== 0){// comparaison on sizeof(EXIT_CMD)-1 first letter of the commande and the EXIT_CMD

            break;// will happen if user have typed in the terminal that we wanted to exit 
        }
    }
    return 0;
}
