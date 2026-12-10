all : exec

exec : main.o fonction.o
	gcc main.o fonction.o -o exec

main.o: main.c main.h
	gcc -c main.c -o main.o
	
fonction.o : fonction.c main.h
	gcc -c fonction.c -o fonction.o


clean :
	rm *.o
	rm exec
