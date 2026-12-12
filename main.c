#include"main.h"
#include"commun.h"
#include"year.h"
#include"age.h"
#include"crash.h"
#include"compare.h"
#include"purpose.h"

int main(int argc, char* argv[]){
	if(argc!=3){	//On sort du programme si on à pas exactement 3 arguments
		printf("On a ici %d arguments, on en a besoin de 3\n", argc);
		exit(-1);
	}
	if(verifierCSV(argv[2])!=1){
		printf("Le fichier entré en argument n'est pas un .csv\n");
		return 1;	//On return 1 quand ça s'est mal passé
	}
	FILE* f=fopen(argv[2],"r");		//On ouvre le .csv
	if(f==NULL){
		printf("Erreur lors de l'ouverture du fichier %s\n", argv[2]);
		exit(-2);
	}
	printf("Fichier ouvert : %s\n", argv[2]);
	char* tmp=malloc(sizeof(char)*128);
	if(tmp==NULL){
		printf("Erreur d'allocation du tableau de lecture du fichier\n");
		exit(-4);
	}
	if(fgets(tmp, 128, f)==NULL){		//Saute la première ligne qu'il ne faut pas prendre
		printf("Erreur lors du saut de la première ligne du fichier.csv\n");
		fclose(f);
		free(tmp);
		return 1;
	}			
	if(strcmp(argv[1],"YEAR_DATA")==0){
		char* indice=remplirTableauIndice();	
		int** tabYEAR=creationTabYEAR();
		int annee;		
		tabYEAR=remplirTabYEAR(indice,tabYEAR,tmp,f);
		menuYEAR(tabYEAR);
		if(indice != NULL){
    			free(indice);
    		}
    		for(int w=0;w<5;w++){
    			free(tabYEAR[w]);
    		}
    		free(tabYEAR);
	}
	else if(strcmp(argv[1],"AGE_DATA")==0){
        		Age liste = NULL;
		remplirListeAge(f, &liste);
		menuAge(liste);
		libererListe(liste);
    	}
	else if(strcmp(argv[1],"CRASH_DATA")==0){
		AVL* a=NULL;
		a=remplirAVL(a,f);
		menuCrash(a);
		libererAVL(a);
	}
	else if(strcmp(argv[1], "AGE_SPECIFIQUE")==0){
		Age liste=NULL;
		remplirListeAge(f, &liste);
		afficherListe(liste);
		libererListe(liste);
	}
	else if(strcmp(argv[1],"PLACE_DATA")==0){
		menuPlace(f);
	}
	else if(strcmp(argv[1],"PURPOSE_DATA")==0){
		int** tabPURPOSE=creationTabPURPOSE();
		tabPURPOSE=remplirTabPURPOSE(tabPURPOSE,f);
		menuPURPOSE(tabPURPOSE);
		for(int w=0;w<5;w++){
    			free(tabPURPOSE[w]);
    		}
    		free(tabPURPOSE);
	}
	else if(strcmp(argv[1],"COMPARE_DATA")==0){     //On profite du fait qu'on ait déjà rempli un tableau des années en fonctions des severity on peut réutiliser des fonctions de YEAR_DATA pour ce mode là 
    		char* indice = remplirTableauIndice();
    		int** tabCOMPARE = creationTabYEAR();
		tabCOMPARE =remplirTabYEAR(indice, tabCOMPARE, tmp, f);
    		menuCompare(tabCOMPARE);
		free(indice);
    		for(int i=0;i<5;i++){
        			free(tabCOMPARE[i]);
    		}
    		free(tabCOMPARE);
	}
	else{
        		printf("Mode inconnu.\n");
    	}
    	if(f!=NULL){		//On ferme le fichier 
    		fclose(f);
    	}
    	if(tmp!=NULL){		//On libère l'espace alloué dynamiquement de tmp qui nous servait, à la base, à sauter la première ligne mais qu'on a également utiliser dans le YEAR data
    		free(tmp);
    	}
    	return 0;
}					 
		 
