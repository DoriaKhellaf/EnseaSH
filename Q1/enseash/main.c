#include <unistd.h>
#include <string.h>

int main(){

    /* affichage d'un message d'accueil */
    char message[] = "Bienvenue dans le Shell ENSEA. \nPour quitter, tapez 'exit'.\n";
    int message_length = strnlen(message, sizeof(message)); // texte, taille max autorisée
    write(STDOUT_FILENO, message, message_length); // sortie standard, texte afficher, longueur

    /* affichage d'un prompt simple */
    char prompt[] = "enseash % \n";
    int prompt_length = strnlen(prompt, sizeof(prompt));
    write(STDOUT_FILENO, prompt, prompt_length);
}
