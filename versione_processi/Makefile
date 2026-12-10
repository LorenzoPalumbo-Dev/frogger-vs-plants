# Dichiarazione dell'eseguibile
project.out: main.o processes.o menu.o game.o graphic.o declarations.o
	gcc main.o processes.o menu.o game.o graphic.o declarations.o -o project.out -lncurses -lm

# Regole di compilazione per i file oggetto
main.o: main.c menu.h game.h graphic.h declarations.h
	gcc -c main.c -o main.o

processes.o: processes.c menu.h game.h graphic.h declarations.h
	gcc -c processes.c -o processes.o

menu.o: menu.c menu.h game.h graphic.h declarations.h
	gcc -c menu.c -o menu.o

game.o: game.c menu.h game.h graphic.h declarations.h
	gcc -c game.c -o game.o

graphic.o: graphic.c menu.h game.h graphic.h declarations.h
	gcc -c graphic.c -o graphic.o

declarations.o: declarations.c menu.h game.h graphic.h declarations.h
	gcc -c declarations.c -o declarations.o

# Pulizia dei file oggetto e dell'eseguibile
clean:
	rm -f *.o *.out
