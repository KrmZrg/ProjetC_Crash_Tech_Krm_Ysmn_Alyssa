#ifndef MAIN_H
#define MAIN_H
#define GRAS      "\033[1m"
#define RESET		"\033[0m"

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

typedef struct victime{
	int genre;
	int age;
	int type;
	int gravite;
	struct victime* suivant;
}victime;


typedef struct vehicule{
	int plaque;
	int trajet;
	victime* passager;
	struct vehicule* suivant;
}vehicule;
	
	
typedef struct AVL{
	long long cle;
	int equilibre;
	vehicule* accident;
	struct AVL* fg;
	struct AVL* fd;
}AVL;


	
	


int verifierCSV(char *nomFichier);
void buffer();
int** creationTabYEAR();
char* remplirTableauIndice();
int** remplirTabYEAR(char* indice, int** tab, char* tmp, FILE* f);
void menuYEAR(int** tab);
Age recherche(Age liste, int age);
void afficherExtremes(int** tab, int ligne, char* nom);
Age creerAge(int age);
Age ajouter(Age liste, Age a);
void remplirListeAge(FILE *f, Age* liste);
void afficherListe(Age liste);
void afficherStatistiques(Age liste,int sexe,int type);
void menuAge(Age liste);     
void libererListe(Age liste);	
AVL* creerAVL(vehicule* a, long long c);
vehicule* creerVehicule(int v, int t, victime* p);
victime* creerVictime(int g, int a, int t, int gr);
AVL* insertAVL(AVL* a, long long c, int *h);
AVL* rotationDroite(AVL* a);
AVL* rotationGauche(AVL* a);
AVL* doubleRotationGauche(AVL*a);
AVL* doubleRotationDroite(AVL* a);
int max(int a, int b, int c);
int min(int a, int b, int c);
AVL* equilibrage(AVL* a);
AVL* rechercheAVL(AVL* a, long long id);
AVL* remplirAVL(AVL* a, FILE *f);	
void menuCrash(AVL* a);
void libererAVL(AVL* a);
void menuPlace(FILE *f);
int** creationTabPURPOSE();
int** remplirTabPURPOSE(int** tab, FILE* f);
void menuPURPOSE(int** tab);
void afficherComparaison(int **tab, int annee1, int annee2);
void menuCompare(int **tab);
	
#endif
