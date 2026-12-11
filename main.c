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
			printf("Quelle année voulez vous vérifier les stats entre 2005 et 2024\n");
			if(scanf("%d", &annee)!=1){
				printf("Erreur lors du scanf de la valeur de l'année sélectionnée\n");
				exit(-5);
			}
		}while(annee<2005 || annee>2024);
		printf("Pour l'année : %d \n Nombre d'accident : %d \n Nombre d'indemne : %d \n Nombre de tué : %d \n Nombre de blessures graves : %d \n Nombre de blessures légères : %d \n", annee, tab[0][annee-2005], tab[1][annee-2005], tab[2][annee-2005], tab[3][annee-2005], tab[4][annee-2005]);
		char choix[10];
		do{
			printf("\nVoulez-vous afficher les meilleures et pires années ? (oui/non) ");
			scanf(" %s",&choix);
		}while(strcmp(choix,"oui")!=0 && strcmp(choix,"non")!=0);
		if(strcmp(choix,"oui")==0){
			afficherExtremes(tab,0,"Accidents");
        	afficherExtremes(tab,2,"Tues");
        	afficherExtremes(tab,3,"Blesses graves");
        	afficherExtremes(tab,4,"Blesses legers");
		}
	}
	else if(strcmp(argv[1],"AGE_DATA")==0){
        Age liste = NULL;
		remplirListeAge(f, &liste);
		menuAge(liste);
		libererListe(liste);
    	}
	else if(strcmp(argv[1],"CRASH_DATA")==0){

	}
	else{
        	printf("Mode inconnu.\n");
    }
	return 0;
}				
	
	
	
	
	
	
	
	
	
	/*if(strcmp(argv[1],"AGE_DATA")==0){	
	Chainon* pliste=malloc(sizeof(Chainon));
		if(pliste==NULL){
			printf("Erreur lors de l'allocation de la liste chainée\n");
			exit(-6);
		}
		Chainon* tmp=pliste;
		while (fgets(tmp, 128, f) != NULL) {
			int anneeFichier;
   		 	int collision_id;
   			int vehicle_id;
    			int location;
    			int user_type;
    			int severity;
    			int gender;
    			int birth_year;
    			int purpose;
			if(sscanf(tmp, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &anneeFichier, &collision_id, &vehicle_id, &location, &user_type, &severity, &gender, &birth_year, &purpose) != 9){
				printf("Erreur lors du parcours du fichier\n");
				exit(-7);
			}
			int indice = anneeFichier - 2005;
			int age= anneeFichier - birth_year;
        		while(tmp!=NULL){
        			if(tmp->age==age){
        				if(gender==1){
        					if(user_type==1){
        						tmp->tab[0][0]+=1;
        					}
        					else if(user_type==2){
        						tmp->tab[0][1]+=1;
        					}
        					else{
        						tmp->tab[0][2]+=1;
        					}	
        				}
        				else if(gender==2){
        					if(user_type==1){
        						tmp->tab[1][0]+=1;
        					}
        					else if(user_type==2){
        						tmp->tab[1][1]+=1;
        					}
        					else{
        						tmp->tab[1][2]+=1;
        					}
        				}
        				else{
        					if(user_type==1){
        						tmp->tab[2][0]+=1;
        					}
        					else if(user_type==2){
        						tmp->tab[2][1]+=1;
        					}
        					else{
        						tmp->tab[2][2]+=1;
        					}
        				}
 				}       			
        			else{
        				tmp=tmp->suivant;
        			}
        		}
        		if(tmp==NULL){
        			tmp=creerChainon(age,gender,user_type);
        		}
        	}
        	tmp=pliste;
        	int rep;
        	int rep_type;
        	int stat;
        	Chainon* tmp=pliste;
        	int tab[3][3]={0};
        	
        	
        	
        	
        	
        	
        	
        	
        	int dix_m=0;
        	int vinght_m=0;
        	int trente_m=0;
        	int quarante_m=0;
        	int cinquante_m=0;
        	int soixante_m=0;
        	int soixante-dix_m=0;
        	int quatre-vinght_m=0;
        	int nonente_m=0;
        	int cent_m=0;
        	int max_m=0;
        	int dix_f=0;
        	int vinght_f=0;
        	int trente_f=0;
        	int quarante_f=0;
        	int cinquante_f=0;
        	int soixante_f=0;
        	int soixante-dix_f=0;
        	int quatre-vinght_f=0;
        	int nonente_f=0;
        	int cent_f=0;
        	int max=0;
        	do{
        		printf("Quelle genre de personne voulez vous ?\n 0 : sans filtres \n 1 : Juste homme \n 2 : Juste femme \n 3 : Juste non-renseigné \n"); 						//4: Juste conducteur \n 5 : Juste passagers \n 6 : Juste pieton\n");
        		if(scanf("%d", &rep)!=1){
        			printf("Erreur lors du stockage de la réponse\n");
        			exit(-9);
        		}
        	}while(rep!=0 && rep!=1 && rep!=2 && rep!=3);
        	do{
        		printf("Quelle type d'accidents voulez vous ?\n 0 : sans filtre \n 1 : Juste conducteur \n 2 : Juste passager \n 3 : Juste pieton\n");
        		if(scanf("%d", &rep_type)!=1){
        			exit(-10);
        		}	
        	}while(rep!=0 && rep!=1 && rep!=2 && rep!=3);
        	if(rep==0){
        		while(tmp!=NULL){
        			if(tmp->age>=0 && tmp->age<=10){
        				dix_m+=tmp->stats*/
        				
        		
        		
        		
        		
        		
        		//if (indice >= 0 && indice < 20) {

           	 		/* Nombre d'accidents */
            			//tab[0][indice]++;

            			/* Gravité */
            			//switch (severity) {
                			/*case 1:
                    			tab[1][indice]++;   // indemne
                    			break;

                			case 2:
                    			tab[2][indice]++;   // tué
                    			break;

               				case 3:
                    			tab[3][indice]++;   // blessé grave
                    			break;

                			case 4:
                    			tab[4][indice]++;   // blessé léger
                   			 break;
            			}
        		}
    		}*/
				 
		 
