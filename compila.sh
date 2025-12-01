#COMO COMPILAR LA MINISHELL
gcc -c minishell.c -o minishell.o
gcc minishell.o -no-pie -L. -lparser -o minishell