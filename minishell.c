#include "parser.h"
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>
#include <stdlib.h>

int main(void) {

	char buf[1024];
	tline * line;
	int i,j,k,fd,stdin_copy,stdout_copy,stderr_copy;
    pid_t * pid;
    int ** pipe_fd;

	printf("msh> ");	
    
    signal(SIGTSTP,SIG_IGN); //La minishell ignora el ctrl+z cuando lo recibe
    
    //signal(SIGINT,SIG_IGN); para esto hacer un manejador que mande kill?

	while (fgets(buf, 1024, stdin)) {
		
	    line = tokenize(buf);

        pid = malloc(line->ncommands * sizeof(pid_t));
        
        if(line->ncommands > 1){
            pipe_fd = malloc((line->ncommands - 1) * sizeof(int *));

            for (i = 0; i < line->ncommands - 1; i++){
                pipe_fd[i] = malloc(2 * sizeof(int));
            }
        }
        
        //Guardar copias de los descriptores de fichero de entrada,salida,error por si hay redirección para poder restaurarlos
        
        stdin_copy=dup(0); //Guardamos una copia del descriptor de fichero que originalmente apunta a la entrada estandar
        stdout_copy=dup(1); //Guardamos una copia del descriptor de fichero
        stderr_copy=dup(2); //Guardamos una copia del descriptor de fichero

		if (line==NULL) { 
			continue;
		}
		if (line->redirect_input != NULL) {
			printf("redirección de entrada: %s\n", line->redirect_input);

            fd=open(line->redirect_input,O_RDONLY);

            dup2(fd,0); //Redireccionar la entrada estandar
            close(fd);
		}
		if (line->redirect_output != NULL) {
			printf("redirección de salida: %s\n", line->redirect_output);

            fd=open(line->redirect_output,O_WRONLY | O_CREAT | O_TRUNC);

            dup2(fd,1); //Redireccionar la salida estandar
            close(fd);
		}
		if (line->redirect_error != NULL) {
			printf("redirección de error: %s\n", line->redirect_error);

            fd=open(line->redirect_error,O_WRONLY);

            dup2(fd,2); //Redireccionar la salida de error
            close(fd);

		}
		if (line->background) {
			printf("comando a ejecutarse en background\n");
		} 

        /*
        for (j = 0; j < line->ncommands - 1; j++){
            pipe(pipe_fd[j]);
        }
        */
        
        pipe(pipe_fd[0]);

        for (i = 0; i < line->ncommands; i++){
            pid[i] = fork();

            if (pid[i] < 0){
                fprintf(stderr,"Error al crear el proceso hijo");
            }
            else if (pid[i] == 0){
                if (line->ncommands == 2){
                    if (i == 0){        //Si es el primer mandato
                        close(pipe_fd[i][0]);
                        dup2(pipe_fd[i][1], 1);
                        close(pipe_fd[i][1]);
                    }
                    else{               //Si es el segundo mandato
                        close(pipe_fd[i - 1][1]);
                        dup2(pipe_fd[i - 1][0], 0);
                        close(pipe_fd[i - 1][0]);
                        
                    }
                }
                else if(line-> ncommands > 2){
                    if(i == 0){
                    close(pipe_fd[i][0]);
                    //FILE * first_pid_write = fdopen(pipe_fd[i][1], O_WRONLY);
                    dup2(pipe_fd[i][1], 1);
                    }
                    else if(i == line->ncommands - 1){
                        close(pipe_fd[i - 1][1]);
                        //FILE * last_pid_read = fdopen(pipe_fd[i - 1][0], O_RDONLY);
                        dup2(pipe_fd[i - 1][0], 0);
                    }
                    else{
                        close(pipe_fd[i][0]);
                        close(pipe_fd[i - 1][1]);
                        //FILE * medium_pid_write = fdopen(pipe_fd[i][1], O_WRONLY);
                        //FILE * medium_pid_read = fdopen(pipe_fd[i - 1][0], O_RDONLY);
                        dup2(pipe_fd[i][1], 1);
                        dup2(pipe_fd[i - 1][0], 0);
                    }
                }
                execvp(line->commands[i].filename,line->commands[i].argv);
            }
        }

        for(k = 0; k < line-> ncommands - 1; k++){
            close(pipe_fd[k][0]);
            close(pipe_fd[k][1]);
        }

        for(k = 0; k < line->ncommands; k++){
            waitpid(pid[k], NULL, 0);                    
        }

        //Restauramos los descriptores de fichero de entrada,salida,error
        dup2(stdin_copy, 0);
        dup2(stdout_copy, 1);
        dup2(stderr_copy, 2);

        close(stdin_copy);
        close(stdout_copy);
        close(stderr_copy);

       /* pid=fork();


       if (pid<0){

        fprintf(stderr,"Error al crear el proceso hijo");
       }
       else if (pid == 0){ //Proceso Hijo

        execvp(line->commands[0].filename,line->commands[0].argv);


       } */

        
        for (i=0; i<line->ncommands; i++) {
			printf("orden %d (%s):\n", i, line->commands[i].filename);
			for (j=0; j<line->commands[i].argc; j++) {
				printf("  argumento %d: %s\n", j, line->commands[i].argv[j]);
			}

       }
      
        printf("msh> ");

	}
	return 0;
}
