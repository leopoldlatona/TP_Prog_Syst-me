#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <fcntl.h>

#define Buffer_size  256
#define Ns_per_ms 1000000
#define Ms_per_s 1000
#define file_mode 0644 //rw for me, read for others

int main(void){
    struct timespec start, end; //for the timer

    //welcome
    const char *message = "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n";
    write(STDOUT_FILENO, message, strlen(message)); //STDOUT_FILENO means that the message will be written in the default output
    char prompt[Buffer_size] = "enseash % "; //will show how the previous ended

    while(1){
        write(STDOUT_FILENO, prompt, strlen(prompt));

        //read the command
        char answer[Buffer_size]={'\0'};//Since read does not put \0 at the end of the answer the buffer is already written with \0
        ssize_t ans =read(STDIN_FILENO, answer, Buffer_size-1);//Buffer_size-1 because we want to keep at least one \0 at the end

        //exit / ctrl+d
        if (ans == 0){ //For the Ctrl+D ans==0 because nothing has been seen by read
            write(STDOUT_FILENO,"Exit en cours",strlen("Exit en cours"));
            break;
        }
        if (strncmp(answer, "exit", strlen("exit"))==0){
            write(STDOUT_FILENO,"Exit en cours",strlen("Exit en cours"));
            break;
        }
        answer[ans-1]='\0'; //remove the \n of Enter

        //split the line
        char command[Buffer_size]={'\0'};     //We need to separate the command and the argument
        char argument[Buffer_size]={'\0'};
        char redirection[Buffer_size]={'\0'}; //file after < or >, or command after |
        char typeredirection='\0';            //> < | or nothing
        int i = 0;
        while (answer[i] != ' ' && answer[i] != '\0') { //first word
            command[i] = answer[i];
            i = i + 1;
        }
        if (answer[i] == ' ') {
            i = i + 1;
        }

        int j = 0; //argument starts at 0
        while (answer[i] != '\0' && answer[i]!= '<'&& answer[i]!= '>' && answer[i]!= '|') {
            argument[j] = answer[i];
            i = i + 1;
            j = j+ 1;
        }
        if (j > 0 && argument[j-1] == ' ') { //remove the space before < or >
            argument[j-1] = '\0';
        }

        if (answer[i] =='>'|| answer[i]=='<' ||answer[i]=='|') {
            typeredirection=answer[i]; //keep the symbol for the child
            i =i +1;
            while (answer[i] == ' ') { //skip spaces
                i = i +1;
            }
        }
        int k=0;
        while (answer[i]!= '\0') { //the rest
            redirection[k]= answer[i];
            i =i+ 1;
            k = k+ 1;
        }

        //pipe: split the right part too (ex: wc -l)
        char right_command[Buffer_size]={'\0'};
        char right_argument[Buffer_size]={'\0'};
        if (typeredirection == '|') {
            int r =0;
            while (redirection[r] != ' '&& redirection[r]!= '\0') {
                right_command[r] =redirection[r];
                r =r +1;
            }
            if (redirection[r] == ' ') {
                r =r +1;
            }
            int s= 0; //same as j
            while (redirection[r]!='\0') {
                right_argument[s] =redirection[r];
                r= r +1;
                s =s +1;
            }
        }

        int status;// The number which represents how the process ended
        clock_gettime(CLOCK_MONOTONIC, &start); //start timer

        //pipe
        if (typeredirection == '|') {
            int pipefd[2];
            pipe(pipefd); //pipefd[1] write, pipefd[0] read. before fork so both childs get it

            pid_t pid1 = fork();
            if (pid1 == 0) {
                //Left command: its output goes into the pipe
                dup2(pipefd[1], STDOUT_FILENO);//change where we write
                close(pipefd[1]); // we close because we already do the connexion
                if (argument[0] == '\0') { //To do the command before |
                    execlp(command,command, (char *)NULL);
                } else {
                    execlp(command,command, argument, (char *)NULL);
                }
                exit(EXIT_FAILURE);
            }

            pid_t pid2 = fork();
            if (pid2 == 0) {
                //Right command: its input comes from the pipe
                dup2(pipefd[0], STDIN_FILENO);//read from the pipe
                //if not closed wc never stops
                close(pipefd[1]);
                if (right_argument[0] == '\0') {//To do the command after |
                    execlp(right_command,right_command, (char *)NULL);
                } else {
                    execlp(right_command,right_command,right_argument, (char *)NULL);
                }
                exit(EXIT_FAILURE);
            }

            // Parent: close both ends
            close(pipefd[0]);
            close(pipefd[1]); //before waitpid or it blocks
            waitpid(pid1, NULL, 0); //don't need the status of the left one
            waitpid(pid2, &status, 0); //status of the right command, like bash
        }

        //normal command
        else {
            pid_t pid = fork();
            if (pid == 0){
                //Child
                //redirection in the child, not in the parent
                if (typeredirection== '>'){
                    // stdout now goes to the file
                    int fd = open(redirection, O_WRONLY | O_CREAT | O_TRUNC, file_mode); //O_TRUNC = empty the file if it exists
                    dup2(fd, STDOUT_FILENO);
                    close(fd);
                }
                else if (typeredirection== '<') {
                    // stdin now comes from the file
                    int fd = open(redirection, O_RDONLY);
                    dup2(fd, STDIN_FILENO);
                    close(fd);
                }

                if (argument[0] == '\0') {
                    execlp(command, command, (char *)NULL);
                }  else {
                    execlp(command, command, argument, (char *)NULL);
                }//to execute the command
                exit(EXIT_FAILURE);// if the command does not exist
            } else {
                //Parent
                wait(&status);//wait will give status its value
            }
        }

        //prompt
        clock_gettime(CLOCK_MONOTONIC, &end); //stop timer
        long time_ms = (end.tv_sec-start.tv_sec) *Ms_per_s+(end.tv_nsec-start.tv_nsec)/Ns_per_ms; //in ms
        if (WIFEXITED(status)) { // how it has ended if the process has not been killed
            snprintf(prompt, Buffer_size, "enseash [exit:%d|%ldms] %% ", WEXITSTATUS(status),time_ms); //write can't print numbers
        } else if (WIFSIGNALED(status)) {//if it is killed by a signal
            snprintf(prompt, Buffer_size, "enseash [sign:%d|%ldms] %% ", WTERMSIG(status),time_ms);
        }
    }
}