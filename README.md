# TP_EnseaSH

Binôme : Quentin Duchesne & [Prénom Nom de ta binôme]

## Question 1

On utilise l’appel système `write()` sur le descripteur `1` (`STDOUT_FILENO`, sortie standard) pour afficher le message d'accueil une seule fois avant d'entrer dans la boucle principale.

La taille des chaînes constantes est calculée avec `sizeof(...) - 1` afin d'exclure le caractère nul de fin de chaîne (`'\0'`).

Mise en place d'une boucle infinie `while(1)` affichant le prompt et lisant l'entrée clavier avec `read()` sur le descripteur `0` (`STDIN_FILENO`), avec une première gestion de sortie via `strncmp()` sur la commande `exit`.

## Question 2 :

**Lecture et nettoyage de la commande :** La valeur de retour `n` de `read()` indique le nombre d'octets lus. Comme `read()` conserve le retour à la ligne (`'\n'`) et n'ajoute pas de caractère de fin de chaîne, nous remplaçons `'\n'` par `'\0'` pour obtenir un nom de commande valide.

**Création d'un processus fils (`fork`) :** Le shell se duplique afin que l'exécution de la commande n'écrase pas le micro-shell lui-même.

**Exécution (`execlp`) :** Dans le processus fils (`pid == 0`), `execlp(command, command, (char *) NULL)` remplace l'image du processus par l'exécutable recherché dans le `PATH`. En cas d'échec (commande inconnue), le fils se termine immédiatement avec `exit(EXIT_FAILURE)`.

4. **Synchronisation (`wait`) :** Dans le processus père, `wait(&status)` bloque le micro-shell jusqu'à la fin du processus fils, ce qui garantit un affichage ordonné avant le retour au prompt et évite la création de processus zombis.
