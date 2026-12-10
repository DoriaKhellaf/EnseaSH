# EnseaSH
TP Programmation système BOUDIEB KHELLAF
(Q1)


(Q2)

On utilise l'appel read() pour récupérer la commande saisie au clavier. On crée processus fils avec fork() afin d'exécuter cette commande avec execlp(). Le processus père attend la fin du fils grâce à wait() avant de réafficher le prompt.