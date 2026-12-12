#ifndef YEAR_H
#define YEAR_H

#include "main.h"
#include "commun.h"


void modeYEAR(FILE *f, char *tmp);
int** creationTabYEAR();
int** remplirTabYEAR(char* indice, int** tab, char* tmp, FILE* f);
void menuYEAR(int** tab);
void afficherExtremes(int** tab, int ligne, char* nom);
char* remplirTableauIndice();

#endif
