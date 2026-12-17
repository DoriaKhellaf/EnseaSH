#include <unistd.h>
#include <time.h>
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
    

    char message[] = "Bienvenue dans le Shell ENSEA. \nPour quitter, tapez 'exit'.\n enseash % ";
    int message_length = strnlen(message, sizeof(message)); // texte, taille max autorisée
    write(STDOUT_FILENO, message, message_length); // sortie standard, texte afficher, longueur

    while(1){

        char code[BUFSIZE];
        int code_length;

        char time[BUFSIZE];
        int time_length;
    
        char order[BUFSIZE];
        int order_size = sizeof(order);

        struct timespec start;
        struct timespec end;
        
        int n = read(STDIN_FILENO, order, order_size); // entrée standard, texte écrit, taille en mémoire
        
        
        order[strcspn(order, "\n")] = '\0'; // pour qu'il sache que quand on fais entré, le e texte est fini
        
        clock_gettime(CLOCK_REALTIME, &start);

        if(strncmp(order, "exit", BUFSIZE)== 0  || n==0){
                char exit_prompt[] = "Bye Bye\n";
                int exit_prompt_length = strnlen(exit_prompt, sizeof(exit_prompt));
                write(STDOUT_FILENO, exit_prompt, exit_prompt_length);
                exit(EXIT_SUCCESS);
        }
        char *argv[BUFSIZE];

        argv[0]=order;  //le 1er mot commence au début de la ligne
        int nb_argv = 1;

        for(int i = 0; order[i] != '\0'; i++){
            if(order[i] == ' '){
                order[i] = '\0';                //l'espace termine le mot
                argv[nb_argv] = &order[i+1];  //et le mot suivant commence juste après
                nb_argv++;
            }
        }
        argv[nb_argv] = NULL; 


        pid = fork();

        if (pid != 0){
            wait(&status);
            clock_gettime(CLOCK_REALTIME, &end);
        }

        else{
            execvp(argv[0], argv);
            exit(-1);
        }

        char prompt[] = "% ";
        int prompt_length = strnlen(prompt, sizeof(prompt));

        if (WIFEXITED(status)){
            sprintf(code, "enseash [exit:%d|", WEXITSTATUS(status));
            code_length = strnlen(code, sizeof(code));
        }
        else if (WIFSIGNALED(status)){
            sprintf(code, "enseash [sign:%d|", WTERMSIG(status));
            code_length = strnlen(code, sizeof(code));
        }

        write(STDOUT_FILENO, code, code_length);  

        sprintf(time,"%dms]", (int)(end.tv_nsec-start.tv_nsec)/1000000);
        time_length = strnlen(time, sizeof(time));
        write(STDOUT_FILENO, time, time_length);
        write(STDOUT_FILENO, prompt, prompt_length);    
    }
}
