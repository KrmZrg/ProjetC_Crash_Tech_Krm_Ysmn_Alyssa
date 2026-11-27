#ifndef MAIN_H
#define MAIN_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<math.h>	
	
typedef struct Chainon{
    int age;
    int tab[3][3];
    struct Chainon *suivant;
}Chainon;

typedef Chainon* Age;

int** creationTab();
char* remplirTableauIndice();
Age recherche(Age liste, int age);
Age creerAge(int age);
Age ajouter(Age liste, Age a);
void remplirListeAge(FILE *f, Age* liste);
void afficherListe(Age liste);
void afficherStatistiques(Age liste,int sexe,int type);
void menuAge(Age liste);     
void libererListe(Age liste);	
	
	
#endif
