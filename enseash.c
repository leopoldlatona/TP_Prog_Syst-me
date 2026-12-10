#include <unistd.h>
#include <string.h>

#define Buffer_size  256


int main(void){
    const char *message = "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\nenseash %\n";
    write(STDOUT_FILENO, message, strlen(message)); //STDOUT_FILENO means that the message will be written in the default output
    char answer[Buffer_size]={'\0'};//Since read does not put \0 at the end of the answer the buffer is already writtent with \0

    read(STDIN_FILENO, answer, Buffer_size-1);//Buffer_size-1 because we want to keep at least one \0 at the end
    write(STDOUT_FILENO, answer, strlen(answer));
}