#include <unistd.h>
#include <string.h>
# include <sys/types.h> // for pid_t
# include <unistd.h> // for fork
#include <stdio.h> // for perror
#include <stdlib.h> // for exit
#include <sys/wait.h> // for wait and macros WXXX

#define BUFSIZE 100

int main(){

    pid_t pid ;
    int status;
    
    /* affichage d'un message d'accueil */
    char message[] = "Bienvenue dans le Shell ENSEA. \nPour quitter, tapez 'exit'.\n";
    int message_length = strnlen(message, sizeof(message)); // texte, taille max autorisée
    write(STDOUT_FILENO, message, message_length); // sortie standard, texte afficher, longueur

    while(1){ // retour au prompt après chaque commande exécutée

        /* affichage d'un prompt simple */
        char prompt[] = "enseash % ";
        int prompt_length = strnlen(prompt, sizeof(prompt));
        write(STDOUT_FILENO, prompt, prompt_length);
    
        /* lecture de la commande saisie par l'utilisateur */
        char order[BUFSIZE];
        int order_size = sizeof(order);
        int n = read(STDIN_FILENO, order, order_size); // entrée standard, texte écrit, taille en mémoire

        /* pour qu'il sache que quand on fais entré, le texte est fini */
        order[strcspn(order, "\n")] = '\0'; 

        /* si l'utilisateur écrit exit ou exécute ctrl+d */
        if(strncmp(order, "exit", BUFSIZE)== 0  || n==0){

                /* affichage d'un message de fermeture */
                char exit_prompt[] = "Bye Bye\n";
                int exit_prompt_length = strnlen(exit_prompt, sizeof(exit_prompt));
                write(STDOUT_FILENO, exit_prompt, exit_prompt_length);

                /* arrêt du programme */
                exit(EXIT_SUCCESS);
        }

        /* créer un processus fils pour exécuter la commande */
        pid = fork();

        if (pid != 0){
            /* code du père : attente de la fin du processus fils */
            wait(&status);
        }

        else{
            /* code du fils : exécution de la commande saisie */
            execlp(order, order, (char*)NULL); // nom du programme à exécuter, argv[0], indique la fin de la liste
            exit(-1);
        }
    }

}
