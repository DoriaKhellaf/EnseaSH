# EnseaSH - TP de Programmation Système

**AMEL BOUDIEB DORIA KHELLAF 2G1TD1TP2**

## Introduction

L'objectif de ce TP est de réaliser un micro-shell en langage C appelé
enseash, permettant de lire et d'exécuter des commandes Linux.
Pour cela nous avons utilisé les différents appels systèmes étudiés en cours notamment read(), write(), fork(), exec et wait(). Au fur et à mesure des questions, nous avons complété le fichier main.c dont on sauvegarde chaque version sur GitHub.

## Q1. Affichage du message d'accueil et d'un prompt simple

Premièrement, nous avons déclaré deux chaînes de caractères contenant le message d'accueil et le prompt. On utilise l'appel système write() pour les afficher sur la sortie STDOUT_FILENO. 
La longueur des chaînes est calculée pour préciser le nombre d'octets à écrire grâce à un sizeof(). Pour le moment le shell affiche uniquement les messages demandés et n'attend pas encore de commande.

![Résultat Q1](images/Q1.png)

## Q2. Exécution de la commande saisie et retour au prompt

On utilise l'appel système read() pour récupérer la commande saisie
au clavier. On retire le retour à la ligne et à la place on ajoute un \0 pour obtenir la bonne chaîne de caractères.

On crée ensuite un processus fils avec fork() pour exécuter la
commande avec execlp(): cette fonction permet de rechercher
l'exécutable dans le path. Le processus père attend la fin du fils grâce à wait() avant de retourner au prompt. On a placé tout le processus dans une boucle while(1) pour pouvoir exécuter plusieurs commandes successivement.

![Résultat Q2](images/Q2.png)

## Q3. Gestion de la sortie du shell

La commande exit est un cas particulier puisqu'il faut arrêter le shell lui-même. On la détecte avec strncmp() avant la création du fils. L'autre possibilité était d'appuyer sur Ctrl+D sur une ligne vide, où dans ce cas read() renvoie 0.

Dans ces deux cas, on sort de la boucle et on affiche le message
"Bye bye..." à l'aide de write().

![Résultat Q3](images/Q3.png)

## Question 4

Pour afficher comment s'est terminée la commande précédente, on récupère
l'information dans la variable status, dont l'adresse est passée à wait(). Cet entier contient plusieurs informations, on le décode donc avec les macros de syswait.h : si WIFEXITED(status) est vrai, le fils s'est terminé normalement et,WEXITSTATUS(status) donne son code de sortie. Si WIFSIGNALED(status) est vrai, le fils a été tué par un signal et WTERMSIG(status) donne le numéro du signal.

La fonction write() n'affiche que du texte, on ne peut donc pas lui passer directement un entier. On construit d'abord une chaîne de caractères avec snprintf(), qui écrit dans un tableau en mémoire et non à l'écran, par exemple "enseash [exit:0]". On affiche ensuite cette chaîne avec write(), suivie de la fin du prompt.
Au tout premier tour, aucune commande n'a encore été lancée et le prompt reste donc le prompt simple.


![Résultat Q4](images/Q4-1.png)

Pour tester l'affichage d'un signal, on lance une commande qui ne se termine pas toute seule (cat) puis on la tue avec kill -9 depuis un second terminal. Le prompt affiche alors [sign:9].

![Résultat Q4 avec signal (SIGKILL)](images/Q4-2.png)


## Question 5

Pour mesurer le temps d'exécution, on utilise clock_gettime() qui remplit une structure timespec contenant les éléments tv_sec (les secondes) et tv_nsec (les nanosecondes) qu'on choisira par la suite. On relève le temps une première fois juste avant le fork(), puis une seconde fois juste après le wait(), quand le fils est terminé.

La durée est la différence entre les deux mesures. On convertit les nanosecondes en millisecondes (division par 1000000). Si on ne regardait que les secondes, toutes les commandes rapides afficheraient 0 ms. On a utilisé une horloge standard CLOCK_REALTIME.


![Résultat Q5](images/Q5.png)


## Question 6

 On veut découper order en plusieurs arguments pour pouvoir exécuter des commandes avec des arguments. On va donc créer un tableau de chaînes de caractères args qui contiendra les différents arguments. On va ensuite parcourir order et chaque fois qu'on rencontre un espace, on va remplacer cet espace par un caractère nul '\0' pour marquer la fin d'un argument. On va également garder une trace du nombre d'arguments trouvés dans nb_args. Enfin, on va ajouter un pointeur NULL à la fin du tableau args pour indiquer la fin de la liste d'arguments.
 
 ![Résultat Q6](images/Q6-1.png)
![Résultat Q6 avec ls -l](images/Q6-2.png)
![Résultat Q6 avec ls -l -a](images/Q6-3.png)


## Question 7

On ajoute la gestion des redirections d'entrée et de sortie à notre shell. Por cela, on parcourt le tableau argv pour détecter les opérateurs > et <.

'>' va rediriger la sortie standard vers un fichier. On utilise open() pour ouvrir ou créer le fichier, puis dup2() pour rediriger la sortie standard vers celui-ci.

'<' va rediriger l'entrée standard depuis un fichier. On utilise également open() et dup2() pour que la commande lise directement le contenu du fichier.

Après avoir effectué la redirection, l'opérateur et le nom du fichier sont retirés des arguments transmis à execvp().

![Résultat Q7](images/Q7_2.png)
![Résultat Q7, fichier créé](images/Q7.png)

Quand on écrit 'ls > filelist.txt', la commande ls est écrite dans le fichier filelist.txt plutôt que dans le terminal.

Ensuite, avec 'wc -l < filelist.txt' on vérifie que la commande wc lit le contenu du fichier et compte le nombre de lignes. Le résultat obtenu est 3, ce qui correspond aux trois lignes présentes dans le fichier.


## Conclusion

À travers ce TP, nous avons réalisé progressivement un micro-shell fonctionnel en langage C. En partant d'un simple affichage de message d'accueil et de prompt, nous avons ajouté la lecture et l'exécution de commandes Linux, puis la gestion de la fermeture du shell avec exit ou Ctrl+D.

Nous avons ensuite enrichi notre programme pour afficher le code de retour ou le signal ayant interrompu la dernière commande, ainsi que son temps d'exécution. Enfin, nous avons ajouté la possibilité d'exécuter des commandes avec plusieurs arguments et de gérer les redirections d'entrée et de sortie à l'aide de < et >.