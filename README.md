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