#include"main.h"





int main(int argc, char* argv[]){
	if(argc!=3){
		printf("On a ici %d arguments, on en a besoin de 3\n", argc);
		exit(-1);
	}
	FILE* f=fopen(argv[2],"r");
	if(f==NULL){
		printf("Erreur lors de l'ouverture du fichier %s\n", argv[2]);
		exit(-2);
	}
	printf("Fichier ouvert : %s\n", argv[2]);
	int** tab=creationTab();
	char* tmp=malloc(sizeof(char)*128);
	if(tmp==NULL){
		printf("Erreur d'allocation du tableau de lecture du fichier\n");
		exit(-4);
	}
			
	fgets(tmp, 128, f);
	char* indice=remplirTableauIndice();
	if(strcmp(argv[1],"YEAR_DATA")==0){
		int annee;		
		while(fgets(tmp,128,f)!=NULL){
			if(tmp[2]=='0'){
					for(int i=0; i<5; i++){
						if(tmp[3]==indice[i+5]){
							tab[0][i]++;
							for(int j=1; j<5; j++){
								if(tmp[20]==';'){
									if(tmp[21]==indice[j]){
										tab[j][i]++;
									}								
								}
								else{
									if(tmp[20]==indice[j]){
										tab[j][i]++;
									}
								}
							}
						}
					}
			}
			if(tmp[2]=='1'){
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
			if(tmp[2]=='2'){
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
		do{
			printf(GRAS "Quelle année voulez vous vérifier les stats entre 2005 et 2024\n"RESET);
			while(scanf("%d", &annee)!=1){
				printf("Choix invalide, recommence : \n");
    				buffer();
    			}
    			buffer();
		}while(annee<2005 || annee>2024);
		printf("\n");
		printf("Pour l'année : %d \n 🚘️ Nombre d'accident : %d\n ⚪️Nombre d'indemne : %d \n 🔴️Nombre de tué : %d \n 🟠️Nombre de blessures graves : %d \n 🟡️Nombre de blessures légères : %d \n", annee, tab[0][annee-2005], tab[1][annee-2005], tab[2][annee-2005], tab[3][annee-2005], tab[4][annee-2005]);
		char choix[10];
		do{
			printf(GRAS "\nVoulez-vous afficher les meilleures et pires années ? (oui/non) "RESET);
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
	else{
        	printf("Mode inconnu.\n");
    	}
	return 0;
}	
				 
		 
