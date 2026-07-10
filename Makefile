
CC = gcc
CFLAGS = -Wall -Wextra

main: main.c
	${CC} main.c -o main ${CFLAGS}