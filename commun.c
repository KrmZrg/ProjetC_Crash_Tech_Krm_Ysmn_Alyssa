#include "commun.h"

int verifierCSV(char *nomFichier){ //Renvoie 1 si le nom du fichier entré en argument est un .csv, 0 sinon
	int longueur = strlen(nomFichier);	//Fonction qui nous permet d'avoir le nombre de caractères d'une chaine de caractères
	if(longueur < 4){	        //Si le nom du fichier entré en argument a strictement moins de 4 caractère, alors on sait dors et déjà que ce n'est pas une .csv car sa impliquerait que l'un des quatres ne fait pas partie du nom du Fichier  
		return 0;
	}
	if(strcmp(nomFichier + longueur - 4, ".csv") == 0){		//La formule nous permet d'avoir les quatres derniers caractères et on le compare donc avec la chaine ".csv" si c'est la même strcmp() va renvoyer 0 et donc la fonction verifierCSV va renvoyer 1 
        		return 1;
    	}
	return 0; //Sinon on renvoie 0 pour dire que le fichier n'est pas un .csv
}


void buffer(void){				//Pour que à chaque fois qu'on utilise un scanf on puisse supprimer les valeurs indésirable ex: si on demande un entier et que l'utilisateur rentre une chaine de caractères alors on supprimes les éléments indésirables
    	int c;
    	while((c = getchar()) != '\n' && c != EOF);
}

