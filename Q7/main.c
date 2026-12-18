#include <unistd.h>
#include <time.h>
#include <string.h>
# include <sys/types.h> // for pid_t
# include <unistd.h> // for fork
#include <stdio.h> // for perror
#include <stdlib.h> // for exit
#include <sys/wait.h> // for wait and macros WXXX
#include <fcntl.h> // for open

#define BUFSIZE 100

int main(){

    pid_t pid ;
    int status;
    
    /* affichage d'un message d'accueil  et du premier prompt */
    char message[] = "Bienvenue dans le Shell ENSEA. \nPour quitter, tapez 'exit'.\n enseash % ";
    int message_length = strnlen(message, sizeof(message)); // texte, taille max autorisée
    write(STDOUT_FILENO, message, message_length); // sortie standard, texte afficher, longueur

    while(1){ // retour au prompt après chaque commande exécutée

        char code[BUFSIZE];
        int code_length;

        char time[BUFSIZE];
        int time_length;
    
        char order[BUFSIZE];
        int order_size = sizeof(order);

        /* variables permettant de stocker les temps de début et de fin d'exécution de la commande */
        struct timespec start;
        struct timespec end;
        
        /* lecture de la commande saisie par l'utilisateur */
        int n = read(STDIN_FILENO, order, order_size); // entrée standard, texte écrit, taille en mémoire
        
        /* pour qu'il sache que quand on fais entré, le texte est fini */
        order[strcspn(order, "\n")] = '\0'; 
        
        /* enregistrement de l'instant de début d'exécution de la commande */
        clock_gettime(CLOCK_REALTIME, &start);

        /* si l'utilisateur écrit exit ou exécute ctrl+d */
        if(strncmp(order, "exit", BUFSIZE)== 0  || n==0){

            /* affichage d'un message de fermeture */
                char exit_prompt[] = "Bye Bye\n";
                int exit_prompt_length = strnlen(exit_prompt, sizeof(exit_prompt));
                write(STDOUT_FILENO, exit_prompt, exit_prompt_length);

                /* arrêt du programme */
                exit(EXIT_SUCCESS);
        }

        char *argv[BUFSIZE];

        argv[0]=order;  //le 1er mot commence au début de la ligne
        int nb_argv = 1;

        /* parcours d ela commande pour séparer les différents arguments */
        for(int i = 0; order[i] != '\0'; i++){
            if(order[i] == ' '){
                order[i] = '\0';                //l'espace termine le mot
                argv[nb_argv] = &order[i+1];  //et le mot suivant commence juste après
                nb_argv++;
            }
        }

        argv[nb_argv] = NULL; // indique la fin de la liste

        /* créer un processus fils pour exécuter la commande */
        pid = fork();

        if (pid != 0){
            /* code du père : attente de la fin du processus fils */
            wait(&status);

            /* enregistrement de l'instant de fin d'exécution de la commande */
            clock_gettime(CLOCK_REALTIME, &end);
        }

        else{
            /* code du fils */ 

            /* gestion des redirections*/
            for (int i=0; argv[i]!=NULL; i++){

                /* redirection de la sortie standard avec > */
                if (strncmp(argv[i], ">", BUFSIZE) == 0){
                    int fd = open(argv[i+1], O_WRONLY | O_CREAT | O_TRUNC, 0666);
                    dup2(fd, STDOUT_FILENO);
                    close(fd);
                    argv[i] = NULL;
                    break;        
                }

                /* Redirection de l'entrée standard avec < */
                else if (strncmp(argv[i], "<", BUFSIZE) == 0) {
                    int fd = open(argv[i+1], O_RDONLY);
                    dup2(fd, STDIN_FILENO);
                    close(fd);
                    argv[i] = NULL;
                    break;
                }
            }

            /* exécution de la commande saisie */
            execvp(argv[0], argv);
            exit(-1);
        }

        /* préparation du caractère séparant le statut d'une prochaine saisie */
        char prompt[] = "% ";
        int prompt_length = strnlen(prompt, sizeof(prompt));

        /* vérification du mode de terminaison du processus fils */
        if (WIFEXITED(status)){

            /* récupérer le code de retour si le processus c'est terminé correctement */
            sprintf(code, "enseash [exit:%d|", WEXITSTATUS(status));
            code_length = strnlen(code, sizeof(code));
        }

        else if (WIFSIGNALED(status)){
            /* récupérer le numéro du signal si le processus a été interrompu */
            sprintf(code, "enseash [sign:%d|", WTERMSIG(status));
            code_length = strnlen(code, sizeof(code));
        }

        /* affichage du prompt suivi du statut de la dernière commande exécutée*/
        write(STDOUT_FILENO, code, code_length);  

        /* afficher la durée d'exécution de la commande */
        sprintf(time,"%dms]", (int)(end.tv_nsec-start.tv_nsec)/1000000);
        time_length = strnlen(time, sizeof(time));
        write(STDOUT_FILENO, time, time_length);
        write(STDOUT_FILENO, prompt, prompt_length);    
    }
}
