#ifndef CRASH_H
#define CRASH_H

#include "main.h"
#include "commun.h"


void modeCRASH(FILE *f);
AVL* creerAVL(vehicule* a, long long c);
vehicule* creerVehicule(int v, int t, victime* p);
victime* creerVictime(int g, int a, int t, int gr);
AVL* insertAVL(AVL* a, long long c, int *h);
AVL* rotationDroite(AVL* a);
AVL* rotationGauche(AVL* a);
AVL* doubleRotationGauche(AVL* a);
AVL* doubleRotationDroite(AVL* a);
int max(int a,int b,int c);
int min(int a,int b,int c);
AVL* equilibrage(AVL* a);
AVL* rechercheAVL(AVL* a,long long id);
AVL* remplirAVL(AVL* a,FILE *f);
void menuCrash(AVL* a);
void libererAVL(AVL* a);


#endif
