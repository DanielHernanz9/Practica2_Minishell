gcc -g -Wall -Wextra -c myshell.c -o myshell.o
gcc myshell.o -no-pie -L. -lparser -o myshell