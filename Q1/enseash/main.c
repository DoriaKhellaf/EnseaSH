#include <unistd.h>
#include <string.h>

int main(){

    char message[] = "Bienvenue dans le Shell ENSEA. \nPour quitter, tapez 'exit'.\n";
    int message_length = strlen(message);
    write(STDOUT_FILENO, message, message_length); // sortie standard, texte afficher, longueur


    char prompt[] = "enseash % \n";
    int prompt_length = strlen(prompt);
    write(STDOUT_FILENO, prompt, prompt_length);
}
