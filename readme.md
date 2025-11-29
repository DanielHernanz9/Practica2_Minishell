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

COMO COMPILAR LA LIBRERIA

1. Compilar el fichero .c en un objeto (sin enlazar):
    gcc -c libreria.c                   //-o libreria.o (esto no hace falta)
    gcc -c libreria.c -Wall -Wextra -o libreria.o
2. Una vez se tiene el fichero .o, se enlaza la libreria estatica:
    ar -rv liblibreria.a libreria.o
3. Compilar test (el programa que usa la libreria, sin enlazar):
    gcc -c test.c -o test.o
4. Se enlaza test con la libreria
    gcc test.o -L. -llibreria -o test