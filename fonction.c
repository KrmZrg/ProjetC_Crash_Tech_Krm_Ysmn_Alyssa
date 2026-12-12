#include"main.h"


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

AVL* creerAVL(vehicule* a,long long c){	// Création de l'AVL des accidents 
	AVL* pArbre=malloc(sizeof(AVL));
	if(pArbre==NULL){
		printf("Erreur lors de l'allocation de l'AVL\n");
		exit(-15);
	}
	pArbre->accident=a;	//Il s'agit de la liste chainée de véhicule 
	pArbre->cle=c;		//La clé (CQFD)
	pArbre->equilibre=0;
	pArbre->fg=NULL;
	pArbre->fd=NULL;
	return pArbre;
}


vehicule* creerVehicule(int v, int t, victime* p){	//Création de la liste chainée de véhicule (ou juste un Chainon)
	vehicule* tmp=malloc(sizeof(vehicule));
	if(tmp==NULL){
		printf("Erreur d'allocation de la liste chainée de véhicules\n");
		exit(-16);
	}
	tmp->plaque=v; //Le vehicule ID
	tmp->trajet=t; //Le trajet
	tmp->passager= p; //La liste chainée de victime
	tmp->suivant=NULL;
	return tmp;
}


victime* creerVictime(int g, int a, int t, int gr){	//Création de la liste chainée de victime (ou juste un Chainon)
	victime* tmp=malloc(sizeof(victime));
	if(tmp==NULL){
		printf("Erreur d'allocation de la liste chainée de passager\n");
		exit(-17);
	}
	tmp->genre=g; //Inutile de commenter 
	tmp->age=a;
	tmp->type=t;
	tmp->gravite=gr;
	tmp->suivant=NULL;
	return tmp;
}

AVL* insertAVL(AVL* a, long long c, int *h){	//Fonction d'insertion d'un AVL dans l'AVL tout en respectant les règles d'équilibrages, l'ordre est dictée par la clée
	if(a==NULL){
		*h=1;
		return creerAVL(NULL,c);
	}
	else if(c<a->cle){
		a->fg=insertAVL(a->fg, c, h);
		*h=-(*h);
	}
	else if(c>a->cle){
		a->fd=insertAVL(a->fd,c,h);
	}
	else{
		*h=0;
		return a;
	}
	if(*h!=0){
		a->equilibre+=*h;
		a=equilibrage(a);
		if(a->equilibre==0){
			*h=0;
		}
		else{
			*h=1;
		}
	}
	return a;
}

AVL* rotationDroite(AVL* a){		// Les fonctions d'équilibrage du cours
	int eq_a, eq_p;
	AVL* pivot=a->fg;
	a->fg=pivot->fd;
	pivot->fd=a;
	eq_a=a->equilibre;
	eq_p=pivot->equilibre;
	a->equilibre=eq_a - min(eq_p, 0, 0) +1;
	pivot->equilibre=max(eq_a +2, eq_a + eq_p +2, eq_p +1);
	return pivot;
}

AVL* rotationGauche(AVL* a){			
	int eq_a, eq_p;
	AVL* pivot=a->fd;
	a->fd=pivot->fg;
	pivot->fg=a;
	eq_a=a->equilibre;
	eq_p=pivot->equilibre;
	a->equilibre=eq_a - max(eq_p, 0, 0) -1;
	pivot->equilibre=min(eq_a -2, eq_a + eq_p -2, eq_p -1);
	return pivot;
}

AVL* doubleRotationGauche(AVL*a){
	a->fd=rotationDroite(a->fd);
	a=rotationGauche(a);
	return a;
}

AVL* doubleRotationDroite(AVL* a){
	a->fg=rotationGauche(a->fg);
	a=rotationDroite(a);
	return a;
}

int max(int a, int b, int c){
	if(a>=b && a>=c){
		return a;
	}
	else if(b>=a && b>=c){
		return b;
	}
	else{
		return c;
	}
}

int min(int a, int b, int c){
	if(a<=b && a<=c){
		return a;
	}
	else if(b<=a && b<=c){
		return b;
	}
	else{
		return c;
	}
}
	
	
AVL* equilibrage(AVL* a){
	if(a->equilibre==-2){
		if(a->fg!=NULL && a->fg->equilibre==1){
			a=doubleRotationDroite(a);
		}
		else{
			a=rotationDroite(a);
		}
	}
	if(a->equilibre==2){
		if(a->fd!=NULL && a->fd->equilibre==-1){
			a=doubleRotationGauche(a);
		}
		else{
			a=rotationGauche(a);
		}
	}
	return a;
}

AVL* rechercheAVL(AVL* a,long long id){	//Fonction qui nous permet de retourner, s'il existe, l'adresse du Noeud ayant pour clée celle qu'on a rentrer en argument, ce noeud n'existe pas on retournera NULL 
	if(a==NULL){
		return NULL;
	}
	else{
		if(a->cle<id){
			return rechercheAVL(a->fd,id);
		}
		else if(a->cle>id){
			return rechercheAVL(a->fg,id);
		}
		else{
			return a;
		}
	}
}
	


AVL* remplirAVL(AVL* a, FILE *f){	//On va remplir l'AVL avec les statistiques qu'on va récuperer dans le .csv
	int year, collision, idvehicule, location, user_type, severity, gender, birth_year, purpose, h; //On fait la même chose que tous les autres modes mais petite particularité on appel vehicule->idvehicule parcequ'il a des problèmes quand on initialise une liste chainée de vehicule, puisque la variable vehicule a le même nom que la structure il a du mal
	while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&year, &collision, &idvehicule,&location, &user_type, &severity, &gender, &birth_year, &purpose)==9){
		int age;
		if(birth_year < 0){
    			age = -1;	//même logique que dans le AGE_DATA
    		}
		else{
    			age = year - birth_year;
		}
		victime* personne=creerVictime(gender,age,user_type,severity); 
		long long total = (long long)year * 100000000LL + collision; 		// C'est la clé			
		AVL* tmp_accident=rechercheAVL(a,total); // Est ce que l'accident fait déjà partie de l'AVL, si oui on aura directement l'adresse du Noeud de l'accident
		if(tmp_accident==NULL){		 // Si l'accident ne fait pas partie de l'AVL on va l'ajouter
			a=insertAVL(a,total,&h);
			tmp_accident=rechercheAVL(a,total);	//On va chercher l'adresse du noeud qu'on vient de creer
			tmp_accident->accident=creerVehicule(idvehicule,purpose,personne); //On lui associe une liste chainée de véhicule
		}
		else{
			vehicule* tmp_vehicule=tmp_accident->accident;	//Si le noeud associé à la clée existe déjà alors on va maintenant travailler sur le vehicule (C'est un peu une logique en forme d'entonoir, le plus général au plus précis)
			while(tmp_vehicule!=NULL && tmp_vehicule->plaque!=idvehicule){
				tmp_vehicule=tmp_vehicule->suivant;		//On cherche si ce vehicule à déjà été enregistré dans l'accident 
			}
			if(tmp_vehicule==NULL){ 			//S'il n'a pas été enregistré, on l'ajoute à la liste chainée des vehicules accidentés
				tmp_vehicule=tmp_accident->accident;
				while(tmp_vehicule->suivant!=NULL){
					tmp_vehicule=tmp_vehicule->suivant;
				}
				tmp_vehicule->suivant=creerVehicule(idvehicule,purpose,personne); // On ajoute à la fin de la liste chainée le véhicule inexistant en question à la même manière qu'une file				
			}
			else{		//Si le véhicule fait déjà parti de la liste chainée
				victime* tmp_victime=tmp_vehicule->passager;		
				while(tmp_victime->suivant!=NULL){	//Remarque : On ne peut pas avoir de segfault puisque si on rentre dans cette condition sa sous-entend qu'on a déjà créé le véhicule, et quand on le crait on lui associe instantanément un chainon dans sa liste de victime ce qui nous empêche d'avoir une erreur
					tmp_victime=tmp_victime->suivant;
				}
				tmp_victime->suivant=personne;
			}
		}
	}
	return a;
}	

void menuCrash(AVL* a){			//De la même manière que AGE_DATA, on a la partie qui fait intervenir l'utilisateur sauf qu'au lieu d'avoir une fonction qui va nous permettre d'afficher les statistiques, on a simplement écrit l'affichage ici comme des bourins
	long long reponse=0;
	int annee;
	long long Id;
	printf("L'année de l'accident (2005-2024):\n");
	do{
		while(scanf("%d", &annee)!=1){
			printf("Choix invalide, recommence : ");
    			buffer();
    		}
    		buffer();
    	}while(annee<2005 || annee>2024);
    	printf("L'ID de l'accident (0 à 99999999) :\n");
    	do{
		printf("8 chiffres max\n");
		while(scanf("%lld", &Id)!=1){
			printf("Choix invalide, recommence : ");
    			buffer();
    		}
    		buffer();
    	}while(Id<0 || Id>99999999);
	reponse = (long long)annee*100000000LL + Id;
	AVL* tmp_AVL=rechercheAVL(a,reponse);
	if(tmp_AVL==NULL){
		printf("L'année ainsi que l'ID ne correspondent à aucun accident\n");
		return;
	}
	else{
		vehicule* tmp_vehicule=tmp_AVL->accident; 
		victime* tmp_victime;
		unsigned int nbr_victime;
		unsigned int nbr_vehicule=1;
		while(tmp_vehicule!=NULL){
			printf("\n ================================= \n");
			printf("          Véhicule numéro %u ",nbr_vehicule);
			printf("\n ================================= \n");
			printf("\nID du véhicule : %d \nTrajet : %d \n\n", tmp_vehicule->plaque, tmp_vehicule->trajet);
			tmp_victime=tmp_vehicule->passager;
			nbr_victime=1;
			while(tmp_victime!=NULL){
				printf("Victime numéro %u\n", nbr_victime);
				if(tmp_victime->genre==1){
					printf("Genre : Masculin\n");
				}
				else if(tmp_victime->genre==2){
					printf("Genre : Féminin\n");
				}
				else{
					printf("Genre : Autre\n");
				}
				if(tmp_victime->age==-1){
					printf("Age : Non relevé\n");
				}
				else{
					printf("Age : %d\n", tmp_victime->age);
				}
				if(tmp_victime->type==1){
					printf("Type : Conducteur\n");
				}
				else if(tmp_victime->type==2){
					printf("Type : Passager\n");
				}
				else{
					printf("Type : Pieton\n");
				}
				if(tmp_victime->gravite==1){
					printf("Gravité : Indemne\n");
				}
				else if(tmp_victime->gravite==2){
					printf("Gravité : Tué\n");
				}
				else if(tmp_victime->gravite==3){
					printf("Gravité : Blessé grave\n");
				}
				else{
					printf("Gravité : Blessé léger\n");
				}
				nbr_victime++;
				tmp_victime=tmp_victime->suivant;
				printf("\n \n");
			}
			printf("\n");
			tmp_vehicule=tmp_vehicule->suivant;
			nbr_vehicule++;
		}
	}
}
	
void libererAVL(AVL* a){		//Permet de libérer l'espace allouée dynamiquement
    	if(a == NULL){
        	return;
    	}
	libererAVL(a->fg);	//On libère le fils gauche en récursif	parcours Postfixe
	libererAVL(a->fd);	//On libère le fils droit en récursif
	vehicule *v = a->accident; 		
    	while(v != NULL){			//Pour chaques noeuds, on libère la liste chainée de véhicules
        	victime *p = v->passager;
		while(p != NULL){		//Pour chaques véhicules, on libère la liste chainée de victime 
            		victime *tmpVictime = p;
            		p = p->suivant;
            		free(tmpVictime);
        	}
		vehicule *tmpVehicule = v;
        	v = v->suivant;
        	free(tmpVehicule);
    	}
	free(a);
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
	



	
