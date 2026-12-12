#include "place.h"


void modePLACE(FILE *f){
	menuPlace(f);
}

void menuPlace(FILE *f){		//L'intégralité du mode PLACE_DATA se trouve ici, pas d'autres fonctions, comme les autres modes on parcours le .csv avec fscanf, on travail pour des valeurs de "location"=2 puisqu'on veut le passager avant, puis on ajoute en fonction de "severity" la valeur qui est associée à cette dernière, on a également une variable total qui va nous permettre par la suite de dégager un pourcentage ensuite on affiche le tout  
	long long mort=0;
	long long blesse_grave=0;
	long long blesse_leger=0;
	long long indemne=0;
	long long total=0;
	int year, collision, vehicule, location, user_type, severity, gender, birth_year, purpose;
	while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&year, &collision, &vehicule,&location, &user_type, &severity, &gender, &birth_year, &purpose)==9){
		if(location==2){
			total++;
			if(severity==1){
				indemne++;
			}
			else if(severity==2){
				mort++;
			}
			else if(severity==3){
				blesse_grave++;
			}
			else{
				blesse_leger++;
			}
		}
	}
	if(total==0){	//Pour éviter d'avoir à diviser par 0
		printf("Aucun accident n'a été enregistrée\n");
		return;
	}
	float proportion=((float)mort/total)*100;
	printf("%.2f%% des passagers avants sont décédées\n", proportion);
	proportion=((float)blesse_grave/total)*100;
	printf("%.2f%% des passagers avants sont gravement blessés\n", proportion);
	proportion=((float)blesse_leger/total)*100;
	printf("%.2f%% des passagers avants sont légerement blessés\n", proportion);	
	proportion=((float)indemne/total)*100;
	printf("%.2f%% des passagers avants s'en sont sortis indemne\n", proportion);
}
