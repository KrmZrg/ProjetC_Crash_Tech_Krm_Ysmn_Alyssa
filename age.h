#ifndef AGE_H
#define AGE_H

#include "main.h"
#include "commun.h"


void modeAGE(FILE *f);
Age creerAge(int age);
Age recherche(Age liste, int age);
Age ajouter(Age liste, Age a);
void remplirListeAge(FILE *f, Age *liste);
void afficherListe(Age liste);
void afficherStatistiques(Age liste, int sexe, int type);
void menuAge(Age liste);
void libererListe(Age liste);


#endif
