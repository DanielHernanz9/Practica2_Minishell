#COMO COMPILAR LA MINISHELL
gcc -g -Wall -Wextra -c minishell.c -o minishell.o
gcc minishell.o -no-pie -L. -lparser -o minishell
