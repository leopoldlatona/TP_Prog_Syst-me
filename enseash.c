#include <unistd.h>
#include <string.h>
#include <sys/wait.h> 
#include <stdlib.h> 
#include <stdio.h>   
#include <time.h>
#define Buffer_size  256
#define Ns_per_ms 1000000
#define Ms_per_s 1000

int main(void){
    struct timespec start, end;
    const char *message = "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n";
    write(STDOUT_FILENO, message, strlen(message)); //STDOUT_FILENO means that the message will be written in the default output
    char prompt[Buffer_size] = "enseash % "; //will show how the previous ended
    while(1){
        write(STDOUT_FILENO, prompt, strlen(prompt ));
    char answer[Buffer_size]={'\0'};//Since read does not put \0 at the end of the answer the buffer is already writtent with \0

    ssize_t ans =read(STDIN_FILENO, answer, Buffer_size-1);//Buffer_size-1 because we want to keep at least one \0 at the end
    if (ans == 0){ //For the Crtl+D ans==0 because nothing has been seen by read
        write(STDOUT_FILENO,"Exit en cours",strlen("Exit en cours"));
        break;
    }
    if (strncmp(answer, "exit", strlen("exit"))==0){
        write(STDOUT_FILENO,"Exit en cours",strlen("Exit en cours"));
        break;

    }
    answer[ans-1]='\0'; 
    char command[Buffer_size]={'\0'};     //We need to separate the command and the argument
    char argument[Buffer_size]={'\0'};
    int i = 0;
    while (answer[i] != ' ' && answer[i] != '\0') {
        command[i] = answer[i];
        i = i + 1;
    }
    if (answer[i] == ' ') {
        i = i + 1;
    }
    int j = 0;
    while (answer[i] != '\0') {
        argument[j] = answer[i];
        i = i + 1;
        j = j + 1;
    }

    clock_gettime(CLOCK_MONOTONIC, &start);

    pid_t pid = fork();
    if (pid == 0){
        //Child
        if (argument[0] == '\0') {
            execlp(command, command, (char *)NULL);
        } else {
            execlp(command, command, argument, (char *)NULL);
        }//to execute the command
        exit(EXIT_FAILURE);// if the command does not exist
    } else {
        //Parent
        int status;// The number which represent how the process ended
        wait(&status);//wait will give status its value
        clock_gettime(CLOCK_MONOTONIC, &end);
        long time_ms = (end.tv_sec-start.tv_sec) *Ms_per_s+(end.tv_nsec-start.tv_nsec)/Ns_per_ms;
        if (WIFEXITED(status)) { // how it has ended if the process has not been killed
            snprintf(prompt, Buffer_size, "enseash [exit:%d|%ldms] %% ", WEXITSTATUS(status),time_ms);
        } else if (WIFSIGNALED(status)) {//if it is killed by a signal
            snprintf(prompt, Buffer_size, "enseash [sign:%d|%ldms] %% ", WTERMSIG(status),time_ms);
        }
    }
}
}