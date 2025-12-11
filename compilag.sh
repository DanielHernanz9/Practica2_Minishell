#COMO COMPILAR LA MINISHELL PARA DEPURACIÓN
gcc -g -Wall -Wextra -c minishell.c -o minishell.o
gcc minishell.o -no-pie -L. -lparser -o minishell