#include "year.h"


void modeYEAR(FILE *f, char *tmp){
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

int** creationTabYEAR(){			//On alloue dynamiquement le tableau dans lequel on va stoquer les statistiques par année, de tel sorte à ce qu'on puisse libérer l'espace à la fin 
	int** tab=malloc(sizeof(int*)*5);
	if(tab==NULL){
		printf("Erreur lors de l'allocation du tableau\n");
		exit(-3);
	}
	for(int u=0; u<5; u++){
		tab[u]=malloc(sizeof(int)*20);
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
		for(int j=0; j<20; j++){
			tab[i][j]=0;
		}
	}
	return tab;
}

char* remplirTableauIndice(){				//Ce tableau va servir à faciliter l'écriture des conditions des fonctions du mode YEAR_DATA
	char* indice=malloc(sizeof(char)*10);
		if(indice==NULL){
			printf("Erreur d'allocation du second tableau de lecture du fichier\n");
				exit(-4);
		}
	indice[0]='0';
	indice[1]='1';
	indice[2]='2';
	indice[3]='3';
	indice[4]='4';
	indice[5]='5';
	indice[6]='6';
	indice[7]='7';
	indice[8]='8';
	indice[9]='9';
	/*indice[10]='10';
	indice[11]='11';
	indice[12]='12';
	indice[13]='13';
	indice[14]='14';
	indice[15]='15';
	indice[16]='16';
	indice[17]='17';
	indice[18]='18';
	indice[19]='19';
	indice[20]='20';
	indice[21]='21';
	indice[22]='22';
	indice[23]='23';
	indice[24]='24';*/
	return indice;
}


int** remplirTabYEAR(char* indice, int** tab, char* tmp, FILE* f){	//On rempli le tableau 2D à partir des données qu'on a lu dans le fichier .csv
	while(fgets(tmp,128,f)!=NULL){
		if(tmp[2]=='0'){	//Dans le .csv on va regarder le 3eme caractère pour filtrer car les 2 premiers nous intéressent pas c'est tjs "20", donc si on a bien ='0' alors on sait que l'année se trouve entre 2005-2009
			for(int i=0; i<5; i++){
				if(tmp[3]==indice[i+5]){ //Même chose on regarde le 4eme caractère, on met i+5 parcequ'on commence à partir de 2005 et non pas 2000
					tab[0][i]++; //Le nombre d'accident total
					for(int j=1; j<5; j++){
						if(tmp[20]==';'){		//On met cette condition parcequ'il y a certaines lignes qui ont pour valeur dans "location" 10 qui correspond au pieton, donc qui va décaler de 1 caractère toute la ligne, c'est pourquoi si on est dans ce cas le 21eme caractère devrait être un ";" et dans ce cas là on regarde celui d'après qui correspond bien à la "severity"
							if(tmp[21]==indice[j]){ //On fait +1 à la valeur associée à la "severity" j de l'année i
								tab[j][i]++;
							}								
						}
						else{
							if(tmp[20]==indice[j]){	//Le cas ou "location"!=10
								tab[j][i]++;
							}
						}
					}
				}
			}
		}
		else if(tmp[2]=='1'){		//La même chose sauf que là on se trouve entre 2010-2019
			for(int i=0; i<10; i++){
				if(tmp[3]==indice[i]){
					tab[0][i+5]++;
					for(int j=1; j<5; j++){
						if(tmp[20]==';'){
							if(tmp[21]==indice[j]){
								tab[j][i+5]++;
							}								
						}
						else{
							if(tmp[20]==indice[j]){
								tab[j][i+5]++;
							}
						}
					}
				}
			}
		}
		else if(tmp[2]=='2'){		//La même chose sauf qu'on se trouve entre 2020-2024
			for(int i=0; i<5; i++){
				if(tmp[3]==indice[i]){
					tab[0][i+15]++;
					for(int j=1; j<5; j++){
						if(tmp[20]==';'){
							if(tmp[21]==indice[j]){
								tab[j][i+15]++;
							}								
						}					
						else{
							if(tmp[20]==indice[j]){
								tab[j][i+15]++;
							}
						}
					}
				}
			}
		}
	}
	return tab; //Remarque on modifie un pointeur donc on a pas besoin de le return mais on ne sait jamais on le fait quand même
}


void menuYEAR(int** tab){
	int annee;
	int boucle=1;
	while(boucle){		//On redemande en boucle tant que l'utilisateur n'aura pas fini sa consultation
		do{
			printf(GRAS "Quelle année voulez vous vérifier les stats entre 2005 et 2024\n"RESET);
			while(scanf("%d", &annee)!=1){		//L'utilisateur rentre l'année dont il a envie de consulter les statistiques
				printf("Choix invalide, recommence : \n");
    				buffer();
    			}
    			buffer();
		}while(annee<2005 || annee>2024);
		printf("\n");
		printf("Pour l'année : %d \n 🚘️ Nombre d'accident : %d\n ⚪️Nombre d'indemne : %d \n 🔴️Nombre de tué : %d \n 🟠️Nombre de blessures graves : %d \n 🟡️Nombre de blessures légères : %d \n", annee, tab[0][annee-2005], tab[1][annee-2005], tab[2][annee-2005], tab[3][annee-2005], tab[4][annee-2005]);	//On affiche les stats correspondant à l'année rentrée par l'utilisateur
		printf("\n");
		do{
			printf(GRAS "Voulez vous consulter une autre année ?\n oui : 1       non : 0\n"RESET);
			while(scanf("%d", &boucle)!=1){
				printf("Choix invalide, recommence : \n");
    				buffer();
    			}
    			buffer();
    		}while(boucle!=0 && boucle!=1);
    	}
    	char choix[10];
	do{
		printf(GRAS "\nVoulez-vous afficher les meilleures et pires années ? (oui/non) "RESET);	//Petit bonus: on lui demande s'il veut qu'on affiche en plus les meilleurs et pires années, dans le sens où la meilleur année est celle dans laquelle il y eu le moins d'accident 
		while(scanf(" %s",choix)!=1){
			printf("Choix invalide, recommence : \n");
    			buffer();
    		}
    		buffer();
	}while(strcmp(choix,"oui")!=0 && strcmp(choix,"non")!=0);
	if(strcmp(choix,"oui")==0){
		printf("\n" GRAS "📊 Meilleures et pires années" RESET "\n");
		afficherExtremes(tab,0,"🚘 Accidents");
		afficherExtremes(tab,2,"💀 Tués");
		afficherExtremes(tab,3,"🚑 Blessés graves");
		afficherExtremes(tab,4,"🩹 Blessés légers");
	}
}



void afficherExtremes(int** tab, int ligne, char* nom){
	int pire=0;	//La pire année donc l'année où il y a eu le plus d'accidents
	int meilleure=0;  //La meilleur année donc celle où il y a eu le moins d'accidents
	for(int i=1;i<20;i++){
		if(tab[ligne][i]>tab[ligne][pire]){		//Logique du maximum, selon une catégorie choisie à l'avance (ligne) on parcours les 20 années pour avoir celle qui a le plus de ...
			pire=i;
		}
		if(tab[ligne][i]<tab[ligne][meilleure]){    //Logique du minimum, même chose sauf que c'est celle qui en a le moins
			meilleure=i;
		}
	}
   	printf("\n%s\n", nom);			//On affiche le tout
   	printf("   🟢 Meilleure année : %d (%d)\n", 2005+meilleure, tab[ligne][meilleure]);
   	printf("   🔴 Pire année      : %d (%d)\n", 2005+pire, tab[ligne][pire]);
} 
