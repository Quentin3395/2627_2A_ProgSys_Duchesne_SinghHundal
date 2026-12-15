# TP_EnseaSH

Binôme : Quentin DUCHESNE -- Arshdeep SINGH HUNDAL

Utilisation de l'IA : utilisation de Gemini en mode apprentissage si besoin, afin d'obtenir des explications plutôt que du code tout fait (notamment pour la question 6).

## Question 1 :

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

Pour mesurer le temps d'exécution d'une commande, on inclut l'en-tête <time.h> et on déclare deux variables de type struct timespec (start et end), qui stockent chacune un nombre de secondes (tv_sec) et de nanosecondes (tv_nsec).

On relève l'horloge avec clock_gettime(CLOCK_MONOTONIC, &start) juste avant la création du processus fils (fork()), puis clock_gettime(CLOCK_MONOTONIC, &end) dès le retour de wait(&status) dans le processus père (lorsque le fils se termine, normalement ou par un signal).

Pour obtenir la durée écoulée en millisecondes sans erreur lorsqu'une commande dépasse une seconde, on combine les deux champs de la structure :

elapsed_ms = (end.tv_sec - start.tv_sec) * 1000 + (end.tv_nsec - start.tv_nsec) / 1000000

Enfin, on met à jour snprintf() pour intégrer cette durée dans le prompt sous la forme enseash [exit:0|10ms] %  ou enseash [sign:9|5ms] % .

## Question 6 :
Pour gérer les commandes avec plusieurs arguments (comme ls -l), on crée la fonction comple_comm() qui découpe la chaîne commande à chaque espace (" ") grâce à strtok().

Les différents mots extraits sont stockés dans le tableau de pointeurs args, terminé par NULL afin de respecter le format attendu par exec. Si aucun mot n'est saisi (args[0] == NULL), on passe directement à l'itération suivante avec continue.

Dans le processus fils (pid == 0), on remplace execlp() par execvp(args[0], args).

