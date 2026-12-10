#include <unistd.h>
#include <string.h>
# include <sys/types.h> // for pid_t
# include <unistd.h> // for fork
#include <stdio.h> // for perror

int main(){

    pid_t pid ;
    int status;

    pid = fork();

    char message[] = "Bienvenue dans le Shell ENSEA. \nPour quitter, tapez 'exit'.\n";
    int message_length = strlen(message);
    write(STDOUT_FILENO, message, message_length); // sortie standard, texte afficher, longueur

    char prompt[] = "enseash % ";
    int prompt_length = strlen(prompt);
    write(STDOUT_FILENO, prompt, prompt_length);
    
    char order[100];
    read(STDIN_FILENO, order, sizeof(order)); // entrée standard, texte écrit, taille en mémoire

    if (pid == -1){
        perror("Fork impossible");
        exit(EXIT_FAILURE);
    }

    else if (pid == 0){
        char simple_order[] = "Today is what happened to yesterday.";
        int simple_order_length = strlen(simple_order);
        write(STDOUT_FILENO, simple_order, simple_order_length);
    }

}
