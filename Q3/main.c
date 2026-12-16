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
    

    char message[] = "Bienvenue dans le Shell ENSEA. \nPour quitter, tapez 'exit'.\n";
    int message_length = strnlen(message, sizeof(message)); // texte, taille max autorisée
    write(STDOUT_FILENO, message, message_length); // sortie standard, texte afficher, longueur

    while(1){

        char prompt[] = "enseash % ";
        int prompt_length = strnlen(prompt, sizeof(prompt));
        write(STDOUT_FILENO, prompt, prompt_length);
    
        char order[BUFSIZE];
        int order_size = sizeof(order);
        int n = read(STDIN_FILENO, order, order_size); // entrée standard, texte écrit, taille en mémoire
        order[strcspn(order, "\n")] = '\0'; // pour qu'il sache que quand on fais entré, le e texte est fini

        if(strncmp(order, "exit", BUFSIZE)== 0  || n==0){
                char exit_prompt[] = "Bye Bye\n";
                int exit_prompt_length = strnlen(exit_prompt, sizeof(exit_prompt));
                write(STDOUT_FILENO, exit_prompt, exit_prompt_length);
                exit(EXIT_SUCCESS);
        }

        pid = fork();

        if (pid != 0){
            wait(&status);
        }

        else{
            execlp(order, order, (char*)NULL); // nom du programme à exécuter, argv[0], indique la fin de la liste
            exit(-1);
        }
    }

}
