
#include <string.h>
#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>



int main(){
    char commande[100];
    const char msg[]="Bienvenue dans le microshell:\n Pour quitter, tapez 'exit' \n: ";
    const char prompt[]="enseash>";
    write(1, msg , sizeof(msg)-1);
    while(1){
        write(1, prompt , sizeof(prompt)-1);
        read(0,commande, sizeof(commande));
    if  (strncmp(commande,"exit",4)== 0){
        // Process the command
            break;
        }
    }
    return 0;
}
