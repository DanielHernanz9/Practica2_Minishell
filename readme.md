Este repostiorio es para realizar la primera practica de la asignatura de sistemas operativos. 
Autores: Marcos Hernández Martín y Daniel Hernanz Corral.

COMO HACER COMMITS EN BASH:

Despues de hacer las modificaciones: 

1. git add <Nombre del fichero cambiado 1> <Nombre del fichero cambiado 2> ...
2. git commit -m "Mensaje del commit"
	2.1 Si no has iniciado sesion, va a dar error y te va a pedir que metas el correo
	    Hacer: git config --global user.name "nombregithub" [Esto es opcional] Opcional
		   git config --global user.email "correogithub"
3. git status muestra todo lo añadido al commit. 
4. git push para subirlo, te pide usuario de github y la contraseña es el token

Para bajar los commit de los demas git pull.

COMO COMPILAR LA MINISHELL
1. gcc -c minishell.c -o minishell.o
2. gcc minishell.o -no-pie -L. -lparser -o minishell