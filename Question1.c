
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
        write(STDOUT_FILENO, prompt , sizeof(prompt)-1);
        read(STDIN_FILENO,commande, sizeof(commande));
    if  (strncmp(commande,EXIT_CMD,sizeof(EXIT_CMD)-1)== 0){

            break;
        }
    }
    return 0;
}
