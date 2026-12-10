#include <unistd.h>
#include <string.h>
#include <sys/wait.h> 

#define Buffer_size  256


int main(void){
    const char *message = "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n";
    write(STDOUT_FILENO, message, strlen(message)); //STDOUT_FILENO means that the message will be written in the default output
    while(1){
        write(STDOUT_FILENO, "enseash % ", 10);
    char answer[Buffer_size]={'\0'};//Since read does not put \0 at the end of the answer the buffer is already writtent with \0

    ssize_t ans =read(STDIN_FILENO, answer, Buffer_size-1);//Buffer_size-1 because we want to keep at least one \0 at the end
    answer[ans-1]='\0';

    pid_t pid = fork();
    if (pid == 0){
        //Child
        execlp(answer, answer, (char *)NULL);//to execute the command
        exit(EXIT_FAILURE);// if the command does not exist
    } else {
        //Parent
        wait(NULL);
    }}
}