#include "purpose.h"



void modePURPOSE(FILE *f){
	int** tabPURPOSE=creationTabPURPOSE();
	tabPURPOSE=remplirTabPURPOSE(tabPURPOSE,f);
	menuPURPOSE(tabPURPOSE);
	for(int w=0;w<5;w++){
    		free(tabPURPOSE[w]);
    	}
    	free(tabPURPOSE);
}

int** creationTabPURPOSE(){			//On alloue dynamiquement le tableau dans lequel on va stoquer les statistiques par année, de tel sorte à ce qu'on puisse libérer l'espace à la fin 
	int** tab=malloc(sizeof(int*)*5);
	if(tab==NULL){
		printf("Erreur lors de l'allocation du tableau\n");
		exit(-3);
	}
	for(int u=0; u<5; u++){
		tab[u]=malloc(sizeof(int)*6);
		if(tab[u]==NULL){
			printf("Erreur lors de l'allocation du tableau\n");
			for(int s=0;s<u;s++){       //On libère tout ce qui avait été alloué avant
				free(tab[s]);
			}
			free(tab);
			exit(-3);
	 	}	
	 }
	 for(int i=0; i<5; i++){
		for(int j=0; j<6; j++){
			tab[i][j]=0;
		}
	}
	return tab;
}



int** remplirTabPURPOSE(int** tab, FILE* f){
	int year, collision, vehicule, location, user_type, severity, gender, birth_year, purpose;
	while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&year, &collision, &vehicule,&location, &user_type, &severity, &gender, &birth_year, &purpose)==9){
		for(int i=1;i<=5;i++){	//On ne part pas jusqu'à 6 car le cas "autres" implique égmalement les valeurs plus grandes que 6 on va donc faire un cas appart 
		 	if(purpose==i){	
				tab[0][i-1]++; //Le nombre d'accident total par trajet, on fait -1 parceque le tableau commence à 0
				for(int j=1; j<=4; j++){
					if(severity==j){ 
						tab[j][i]++;	//On fait +1 à la valeur associée à la "severity"
					}								
				}
			}
		}
		if(purpose>=6){	//Le cas où "purpose" est supérieur ou égale à 6
			tab[0][5]++;
			for(int u=1;u<=4;u++){
				tab[u][5]++;
			}
		}
	}
	return tab; //Remarque on modifie un pointeur donc on a pas besoin de le return mais on ne sait jamais on le fait quand même
}


void menuPURPOSE(int** tab){ //Affichage de tout ça, c'est très bourin aucune suptilité ou finesse on s'en excuse c'est horrible autant à faire qu'à corriger
	printf("\n                    =====================================\n");
	printf("                           Trajet Domicile-Travail :"); 
	printf("\n                    =====================================\n");
	printf("\n Accidents : %d\n",tab[0][0]);
	printf(" Indemnes : %d\n",tab[1][0]);
	printf(" Morts : %d\n",tab[2][0]);
	printf(" Blessé grave : %d\n",tab[3][0]);
	printf(" Blessé léger : %d\n",tab[4][0]);//On va essayer de mettre des commentaires entres les différents trajets pour que vous vous y retrouviez mieux
	// Domicile-Ecole
	printf("\n                    =====================================\n");
	printf("                            Trajet Domicile-Ecole :"); 
	printf("\n                    =====================================\n");
	printf("\n Accidents : %d\n", tab[0][1]);
	printf(" Indemnes : %d\n", tab[1][1]);
	printf(" Morts : %d\n", tab[2][1]);
	printf(" Blessé grave : %d\n", tab[3][1]);
	printf(" Blessé léger : %d\n", tab[4][1]);
	
	//Courses
	printf("\n                    ==================================\n");
	printf("                              Trajet Courses :"); 
	printf("\n                    ==================================\n");
	printf("\n Accidents : %d\n", tab[0][2]);
	printf(" Indemnes : %d\n", tab[1][2]);
	printf(" Morts : %d\n", tab[2][2]);
	printf(" Blessé grave : %d\n", tab[3][2]);
	printf(" Blessé léger : %d\n", tab[4][2]);
	
	//Déplacement professionnel
	printf("\n                    ==============================================\n");
	printf("                           Trajet Déplacement professionnel :"); 
	printf("\n                    ==============================================\n");
	printf("\n Accidents : %d\n", tab[0][3]);
	printf(" Indemnes : %d\n", tab[1][3]);
	printf(" Morts : %d\n", tab[2][3]);
	printf(" Blessé grave : %d\n", tab[3][3]);
	printf(" Blessé léger : %d\n", tab[4][3]);
	
	//Loisirs
	printf("\n                    =====================================\n");
	printf("                              Trajet Loisirs :"); 
	printf("\n                    =====================================\n");
	printf("\n Accidents : %d\n", tab[0][4]);
	printf(" Indemnes : %d\n", tab[1][4]);
	printf(" Morts : %d\n", tab[2][4]);
	printf(" Blessé grave : %d\n", tab[3][4]);
	printf(" Blessé léger : %d\n", tab[4][4]);
	
	//Autres
	printf("\n                   ====================================\n");
	printf("                               Trajet Autres :"); 
	printf("\n		   ====================================\n");
	printf("\n Accidents : %d\n", tab[0][5]);
	printf(" Indemnes : %d\n", tab[1][5]);
	printf(" Morts : %d\n", tab[2][5]);
	printf(" Blessé grave : %d\n", tab[3][5]);
	printf(" Blessé léger : %d\n", tab[4][5]);
}

