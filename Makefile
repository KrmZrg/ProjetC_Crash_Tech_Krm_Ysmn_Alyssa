all : exec

exec :  main.o commun.o year.o age.o crash.o place.o purpose.o compare.o
	gcc main.o commun.o year.o age.o crash.o place.o purpose.o compare.o -o exec


main.o: main.c main.h year.h age.h crash.h place.h purpose.h compare.h commun.h
	gcc -c main.c


commun.o: commun.c commun.h main.h
	gcc -c commun.c


year.o: year.c year.h main.h commun.h
	gcc -c year.c


age.o: age.c age.h main.h commun.h
	gcc -c age.c


crash.o: crash.c crash.h main.h commun.h
	gcc -c crash.c


place.o: place.c place.h main.h commun.h
	gcc -c place.c


purpose.o: purpose.c purpose.h main.h commun.h
	gcc -c purpose.c


compare.o: compare.c compare.h main.h commun.h year.h
	gcc -c compare.c


clean:
	rm -f *.o exec
