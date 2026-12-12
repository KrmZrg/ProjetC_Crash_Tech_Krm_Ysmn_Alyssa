#include "age.h"


void modeAGE(FILE *f){
	Age liste = NULL;
	remplirListeAge(f, &liste);
	menuAge(liste);
	libererListe(liste);
}


void modeAGESPECIFIQUE(FILE *f){
	Age liste=NULL;
	remplirListeAge(f, &liste);
	afficherListe(liste);
	libererListe(liste);
}




Age creerAge(int age){			//On créer un chainon de la liste chainée d'age voir même le début de la liste
    	Age nouveau=malloc(sizeof(Chainon));
    	if(nouveau==NULL){
        		printf("Erreur lors de l'allocation du chainon de la liste d'âge\n");
        		exit(1);
    	}
    	nouveau->age=age;
    	for(int i=0;i<3;i++){
        		for(int j=0;j<3;j++){
            		nouveau->tab[i][j]=0;
        		}
    	}
    	nouveau->suivant=NULL;
    	return nouveau;
}

Age recherche(Age liste, int age){			//Cherche un chainon en particulier en fonction de son age
    	while(liste!=NULL){
        		if(liste->age==age){	//On parcours la liste chainée 
            		return liste;	//Quand on l'a trouvé on retourne son adresse 
       	 	}
        		else{
            		liste=liste->suivant;
        		}
    	}
	return NULL;		//Sinon ça veut dire qu'il n'existe pas et on retourne NULL dans ce cas
}

Age ajouter(Age liste, Age a){		//Pour ajouter un chainon à la liste chainée à la manière d'une pile
    	a->suivant=liste;
    	liste=a;
    	return liste;
}

void remplirListeAge(FILE *f, Age* liste){			//On parcours le fichier pour creer/remplir la liste chainée d'âge
    	int year, collision, vehicule, location, user_type, severity, gender, birth_year, purpose;
	while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&year, &collision, &vehicule,&location, &user_type, &severity, &gender, &birth_year, &purpose)==9){
		int age;
		if(birth_year < 0){  //Le cas où l'année de naissance n'est pas mentionnée
    			age = -1;   //On met l'âge à -1, c'est pour la condition de remplissage de la liste chainée, on ne prends que les âges connus pour en ressortir des statistiques, ceux dont on ne connait pas l'âge ne sont pas pertinent à relever
		}
		else{
    			age = year - birth_year;
		}
		if(age>=0 && age<=104 && user_type>=1 && user_type<=3 && gender>=1 && gender<=3){	//Condition à verifier dont parlait avant
    			Age p=recherche(*liste,age);	//Cherche s'il existe déjà un chainon pour cet âge, si oui on aura son adresse dans p, sinon p vaudra NULL 
            		if(p==NULL){  	//Si aucun chainon n'existe pour cette âge, on va le créer
                			p=creerAge(age);
                			*liste=ajouter(*liste,p);
            		}
            		p->tab[gender-1][user_type-1]++;	//On ajoutes à la valeur du tableau 2D qui correspond au genre et au type en question, remarque on fait -1 parceque c'est décalé à cause de l'indice 0 des tableaux en C
        	}
    	}
}

void afficherListe(Age liste){	//Pour une liste chainée on affiche toutes les statistiques par Age
    	while(liste!=NULL){
		printf("\nAge : %d\n",liste->age);
		printf("👨️🚗 Homme Conducteur : %d\n",liste->tab[0][0]);
        		printf("👨️💺 Homme Passager   : %d\n",liste->tab[0][1]);
        		printf("👨️🚶‍♂️ Homme Pieton     : %d\n",liste->tab[0][2]);
		printf("👩️🚗 Femme Conducteur : %d\n",liste->tab[1][0]);
       	 	printf("👩️💺 Femme Passager   : %d\n",liste->tab[1][1]);
       	 	printf("👩️🚶‍♀️ Femme Pieton : %d\n",liste->tab[1][2]);
		liste=liste->suivant;
    	}
}


void afficherStatistiquesAge(Age liste,int sexe,int type){		//En fonction des demandes de l'utilisateur qu'on aura dans les variables sexe et type on va pouvoir calculer les tranches et les afficher
    	int tranche[21]={0}; //Initialise un tableau à 0
	int total=0;
	while(liste!=NULL){	//On parcours la liste chainée
		int indice=liste->age/5;		//On fait par tranche de 5ans
		if(sexe==-1 && type==-1){		//Si l'utilisateur à choisi d'afficher les stats de tout le monde aussi bien pour le sexe que pour le type
            		for(int i=0;i<2;i++){
                			for(int j=0;j<3;j++){
                    			tranche[indice]+=liste->tab[i][j]; //On ajoute à la tranche d'âge en question toutes les valeurs stoquées dans le tableau 2D
                			}
            		}
        		}
		else if(sexe==-1){		//Si l'utilisateur choisi d'afficher tous les sexes mais avec un type précis
         	  	tranche[indice]+=liste->tab[0][type];  //Remarque pour toute la suite du Mode AGE_DATA, les variables "sexe" et "type" sont demandées à l'utilisateur de tel sorte à ce que la valeur de ses derniers corresponde à l'indice de l'information souhaité dans le tableau 
         	   	tranche[indice]+=liste->tab[1][type];
        		}
		else if(type==-1){		//Si l'utilisateur choisi d'afficher tous les types mais avec un sexe précis
         	   	tranche[indice]+=liste->tab[sexe][0];
         	   	tranche[indice]+=liste->tab[sexe][1];
         	   	tranche[indice]+=liste->tab[sexe][2];
        		}
		else{
            		tranche[indice]+=liste->tab[sexe][type];
        		}
		liste=liste->suivant;
    	}
	for(int i=0;i<21;i++){
        		total+=tranche[i];	//On calcul l'effectif total pour pouvoir calculer le pourcentage
    	}
	printf("\n");
	for(int i=0;i<21;i++){
        		if(tranche[i]!=0 && total>0){
            		printf("%2d-%2d ans : %d personnes (%.2f%%)\n",i*5,i*5+4, tranche[i],100.0*tranche[i]/total); //On affiche le tout avec les pourcentages PS: On a pas fait les barres sorry sorry :) 
        		}
    	}
}


void menuAge(Age liste){		
   	int sexe;
    	int type;
	printf("Sexe ?\n");		//On demande à l'utilisateur le genre qu'il souhaite qu'on affiche
    	printf("-1 : Tous\n");
    	printf("0 : Homme\n");
    	printf("1 : Femme\n");
    	do{
    		while(scanf("%d",&sexe)!=1){
    			printf("Choix invalide, recommence : ");
    			buffer();
    		}
    		buffer();
    	}while(sexe<-1 || sexe>1);
        	printf("\n");			//Pareil pour le type
	printf("Type ?\n");
    	printf("-1 : Tous\n");
    	printf("0 : Conducteur\n");
    	printf("1 : Passager\n");
    	printf("2 : Pieton\n");
    	do{
    		while(scanf("%d",&type)!=1){
    			printf("Choix invalide, recommence : ");
    			buffer();
		}
		buffer();    	
    	}while(type<-1 || type>2);
        	afficherStatistiquesAge(liste,sexe,type);		//Donc on va dans afficherStatistiquesAge() avec les choix de l'utilisateur
}


void libererListe(Age liste){		//Procédure qui nous permet de libérer l'espace alloué par la liste en chainée en libérant tous les chainons 1 à 1
	Age tmp;
	while(liste != NULL){
        	tmp = liste;
        	liste = liste->suivant;
        	free(tmp);
    	}
}
