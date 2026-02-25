all: main

main: main.o
	clang -lm main.o -o main

main.o: main.c
	bear -- clang -c -Wall -Wextra main.c -o main.o
