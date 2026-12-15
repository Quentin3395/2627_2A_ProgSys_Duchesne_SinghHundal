# TP_EnseaSH

Binôme : Quentin DUCHESNE -- Arshdeep SINGH HUNDAL

## Question 1

On utilise l’appel système write() sur le descripteur 1 (STDOUT_FILENO, sortie standard) pour afficher le message d'accueil une seule fois avant d'entrer dans la boucle while.

La taille des chaînes constantes est calculée avec sizeof(...) - 1 afin d'enlever le caractère nul de fin de chaîne ('\0').

Mise en place d'une boucle infinie while(1) affichant le prompt et lisant l'entrée clavier avec read() sur le descripteur 0 (STDIN_FILENO), avec une première gestion de sortie via strncmp() sur la commande exit.

## Question 2 :

La valeur de retour n de read() indique le nombre d'octets lus. Comme read() conserve le retour à la ligne ('\n') et n'ajoute pas de caractère de fin de chaîne, on remplace '\n' par '\0' pour obtenir un nom de commande valide.

Le shell se duplique donc que l'exécution de la commande n'écrase pas le micro-shell lui-même.

Dans le processus fils (pid == 0), execlp(command, command, (char *) NULL) remplace l'image du processus par l'exécutable recherché dans le PATH. En cas d'échec (commande inconnue), le fils se termine immédiatement avec exit(EXIT_FAILURE).

Dans le processus père, wait(&status) bloque le micro-shell jusqu'à la fin du processus fils, ce qui garantit un affichage ordonné avant le retour au prompt et évite la création de processus zombis.

## Question 3 :

Lors d'un <ctrl>+d, l'appel système read() renvoie 0 (fin de fichier). On teste n == 0  après read() pour éviter d'accéder à commande[-1].

Un test (n == 0 || strncmp(...) == 0) permet de détecter aussi bien "ctrl+d" que la commande exit que nous avions déjà fait lors de la question 1.

Avant le return EXIT_SUCCESS;, le shell affiche "Bye bye..." sur STDOUT_FILENO avec write().

## Question 4 :

Pour afficher le code de retour ou le signal de la commande précédente, le prompt passe d'une chaîne constante à un buffer modifiable (char prompt[BUFSIZE]) afin de pouvoir être mis à jour à chaque itération.

Comme la longueur du prompt varie, on remplace sizeof(prompt) - 1 par strnlen(prompt, BUFSIZE) dans l'appel système write(), tout en respectant la consigne d'utilisation des fonctions strn....

Dans le processus père, après wait(&status), on analyse la variable status à l'aide des macros de <sys/wait.h> :
- WIFEXITED(status) vérifie si le processus fils s'est terminé normalement, WEXITSTATUS(status) permet de récupérer le code de retour et de mettre à jour le prompt via snprintf() au format enseash [exit:code] % .
- WIFSIGNALED(status) vérifie si le processus fils a été interrompu par un signal, WTERMSIG(status) récupère le numéro du signal pour formater le prompt sous la forme enseash [sign:signal] % .

## Question 5 :
Pour mesurer le temps écoulé lors d'une execution d'une commande on utilise la librairie time et on déclare 2instanciations,s de de la structure timespec. Le début de la mesure de time_elapsed commence à partir de la creation du process et la fin lorsque le fils est tué.Le calcul se fait grâce au attribut tv_nsec(
struct timespec {
    time_t tv_sec;   
    time_t tv_nsec;}

