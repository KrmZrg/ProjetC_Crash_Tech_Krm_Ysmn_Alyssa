#include "compare.h"



void modeCOMPARE(FILE *f, char *tmp){
//On profite du fait qu'on ait déjà rempli un tableau des années en fonctions des severity on peut réutiliser des fonctions de YEAR_DATA pour ce mode là 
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

void afficherComparaison(int **tab, int annee1, int annee2){
	char *nom[5]={		//Methode beaucoup plus simple pour afficher sans avoir à faire une centaine de printf comme juste en haut c'est moins sale et plus facile à lire et à corriger
		"Accidents",
		"Indemnes",
		"Tues",
		"Blesses graves",
		"Blesses legers"
    	};
	int i1 = annee1-2005;
    	int i2 = annee2-2005;
	printf("\n       ===============================================\n");
    	printf("                  Comparaison %d / %d\n",annee1,annee2);
    	printf("       ===============================================\n");
	for(int i=0;i<5;i++){
		long long val1 = tab[i][i1];	//On va récuperer dans le tableau les severity qu'on va traiter 
        		long long val2 = tab[i][i2];	//Pareil
		float evolution;
		if(val1==0){
	           	evolution = 0;	//Pour éviter de diviser par 0
	         }
	       	else{
	       		evolution = ((float)(val2-val1)/val1)*100; //taux de variation de l'année 1 à l'année 2
	         }
		printf("\n%s\n",nom[i]); //Voilà pourquoi c'est plus simple parceque maintenant on a juste à integrer le tableau nom[] dans la boucle au lieu de faire des printf différents 
		printf("%d : %d\n",annee1,val1);	//On affiche la proportion de la première année pour la serverity i
		printf("%d : %d\n",annee2,val2);	//Même chose pour la deuxième année
		if(evolution>=0){
	           	printf("Evolution : +%.2f %%\n",evolution); //On affiche le taux de variation entre les deux stats pour chaque severity
	        	}
	        	else{
            		printf("Evolution : %.2f %%\n",evolution);
    		}
    	}
}

void menuCompare(int **tab){	//On a toute la partie interface comme le AGE_DATA et en fonction des réponses (donc des années entrées par l'utilisateur) on va dans afficherComparaison() avec pour arguments les indices du tab dont on a besoin 
	int annee1, annee2;
	printf("Sélectionnez 2 années que vous souhaitez comparer\n");		
	do{
		printf("Première année (2005-2024) : ");
		while(scanf("%d",&annee1)!=1){
			printf("Choix invalide\n");
			buffer();
       			}
        		buffer();
     	}while(annee1<2005 || annee1>2024);
	do{
         	printf("Deuxième année (2005-2024) : ");
        		while(scanf("%d",&annee2)!=1){
            		printf("Choix invalide, recommence :");
            		buffer();
        		}
        		buffer();
    	}while(annee2<2005 || annee2>2024);
	afficherComparaison(tab, annee1, annee2);
}
