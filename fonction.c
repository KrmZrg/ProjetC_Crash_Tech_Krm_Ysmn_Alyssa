#include"main.h"


void buffer(void){
    	int c;
    	while((c = getchar()) != '\n' && c != EOF);
}


int** creationTab(){
	int** tab=malloc(sizeof(int*)*5);
	if(tab==NULL){
		printf("Erreur lors de l'allocation du tableau\n");
		exit(-3);
	}
	for(int u=0; u<5; u++){
		tab[u]=malloc(sizeof(int)*20);
		if(tab[u]==NULL){
			printf("Erreur lors de l'allocation du tableau\n");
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

char* remplirTableauIndice(){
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

void afficherExtremes(int** tab, int ligne, char* nom){
	int pire=0;
	int meilleure=0;
	for(int i=1;i<20;i++){
		if(tab[ligne][i]>tab[ligne][pire]){
			pire=i;
		}
		if(tab[ligne][i]<tab[ligne][meilleure]){
			meilleure=i;
		}
	}
    printf("la meilleure annee en terme de %s est : %d avec (%d)  %s \n", nom, 2005+meilleure, tab[ligne][meilleure],nom);
	printf("la pire annee en terme de %s est : %d avec (%d) %s \n", nom, 2005+pire, tab[ligne][pire],nom);
} 






Age creerAge(int age){
    	Age nouveau=malloc(sizeof(Chainon));
    	if(nouveau==NULL){
        	printf("probleme d'allocation");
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

Age recherche(Age liste, int age){
    	while(liste!=NULL){
        	if(liste->age==age){
            		return liste;
        	}
        	else{
            		liste=liste->suivant;
        	}
    	}
	return NULL;
}

Age ajouter(Age liste, Age a){
    	a->suivant=liste;
    	liste=a;
    	return liste;
}

void remplirListeAge(FILE *f, Age* liste){
    	char ligne[300];				//Pour sauter la première ligne qu'il ne faut pas prendre
	fgets(ligne,300,f);
        int year, collision, vehicule, location, user_type, severity, gender, birth_year, purpose;
	while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&year, &collision, &vehicule,&location, &user_type, &severity, &gender, &birth_year, &purpose)==9){
		int age;
		if(birth_year < 0){
    			age = -1;
		}
		else{
    			age = year - birth_year;
		}
		if(age>=0 && age<=104 && user_type>=1 && user_type<=3 && gender>=1 && gender<=3){
    			Age p=recherche(*liste,age);
            		if(p==NULL){
                		p=creerAge(age);
                		*liste=ajouter(*liste,p);
            		}
            		p->tab[gender-1][user_type-1]++;
        	}
    	}
}

void afficherListe(Age liste){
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


void afficherStatistiquesAge(Age liste,int sexe,int type){
    	int tranche[21]={0};
	int total=0;
	while(liste!=NULL){
		int indice=liste->age/5;
		if(sexe==-1 && type==-1){
            		for(int i=0;i<2;i++){
                			for(int j=0;j<3;j++){
                    			tranche[indice]+=liste->tab[i][j];
                			}
            		}
        	}

        	else if(sexe==-1){
            		tranche[indice]+=liste->tab[0][type];
            		tranche[indice]+=liste->tab[1][type];
        	}
		else if(type==-1){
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
        	total+=tranche[i];
    	}
	printf("\n");
	for(int i=0;i<21;i++){
        	if(tranche[i]!=0 && total>0){
            		printf("%2d-%2d ans : %d personnes (%.2f%%)\n",i*5,i*5+4, tranche[i],100.0*tranche[i]/total);
        	}
    	}
}


void menuAge(Age liste){
   	int sexe;
    	int type;
	printf("Sexe ?\n");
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
        	printf("\n");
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
        	afficherStatistiquesAge(liste,sexe,type);
}


void libererListe(Age liste){
	Age tmp;
	while(liste != NULL){
        	tmp = liste;
        	liste = liste->suivant;
        	free(tmp);
    	}
}

AVL* creerAVL(vehicule* a,long long c){
	AVL* pArbre=malloc(sizeof(AVL));
	if(pArbre==NULL){
		printf("Erreur lors de l'allocation de l'AVL\n");
		exit(-15);
	}
	pArbre->accident=a;
	pArbre->cle=c;
	pArbre->equilibre=0;
	pArbre->fg=NULL;
	pArbre->fd=NULL;
	return pArbre;
}


vehicule* creerVehicule(int v, int t, victime* p){
	vehicule* tmp=malloc(sizeof(vehicule));
	if(tmp==NULL){
		printf("Erreur d'allocation de la liste chainée de véhicules\n");
		exit(-16);
	}
	tmp->plaque=v;
	tmp->trajet=t;
	tmp->passager= p;
	tmp->suivant=NULL;
	return tmp;
}


victime* creerVictime(int g, int a, int t, int gr){
	victime* tmp=malloc(sizeof(victime));
	if(tmp==NULL){
		printf("Erreur d'allocation de la liste chainée de passager\n");
		exit(-17);
	}
	tmp->genre=g;
	tmp->age=a;
	tmp->type=t;
	tmp->gravite=gr;
	tmp->suivant=NULL;
	return tmp;
}

AVL* insertAVL(AVL* a, long long c, int *h){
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

AVL* rechercheAVL(AVL* a,long long id){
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
	


AVL* remplirAVL(AVL* a, FILE *f){
	char ligne[300];				//Pour sauter la première ligne qu'il ne faut pas prendre
	fgets(ligne,300,f);
	int year, collision, idvehicule, location, user_type, severity, gender, birth_year, purpose, h; //On fait la même chose que tous les autres modes mais petite particularité on appel vehicule->idvehicule parcequ'il a des problèmes quand on initialise une liste chainée de vehicule, puisque la variable vehicule a le même nom que la structure il a du mal
	while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&year, &collision, &idvehicule,&location, &user_type, &severity, &gender, &birth_year, &purpose)==9){
		int age;
		if(birth_year < 0){
    			age = -1;
    		}
		else{
    			age = year - birth_year;
		}
		victime* personne=creerVictime(gender,age,user_type,severity); 
		long long total = (long long)year * 100000000LL + collision; 		// C'est la clé			
		AVL* tmp_accident=rechercheAVL(a,total); // Est ce que l'accident fait déjà partie de l'AVL, si oui on aura directement l'adresse du Noeud de l'accident
		if(tmp_accident==NULL){		 // Si l'accident ne fait pas partie de l'AVL on va l'ajouter
			a=insertAVL(a,total,&h);
			tmp_accident=rechercheAVL(a,total);
			tmp_accident->accident=creerVehicule(idvehicule,purpose,personne);
		}
		else{
			vehicule* tmp_vehicule=tmp_accident->accident;
			while(tmp_vehicule!=NULL && tmp_vehicule->plaque!=idvehicule){
				tmp_vehicule=tmp_vehicule->suivant;		//On cherche si ce vehicule à déjà été enregistré dans l'accident 
			}
			if(tmp_vehicule==NULL){ 			//S'il n'a pas été impliqué, on l'ajoute à la liste chainée des vehicules accidentés
				tmp_vehicule=tmp_accident->accident;
				while(tmp_vehicule->suivant!=NULL){
					tmp_vehicule=tmp_vehicule->suivant;
				}
				tmp_vehicule->suivant=creerVehicule(idvehicule,purpose,personne); // On ajoute à la fin de la liste chainée le véhicule inexistant en question à la même manière qu'une file				
			}
			else{
				victime* tmp_victime=tmp_vehicule->passager;		//Dans le cas 
				while(tmp_victime->suivant!=NULL){
					tmp_victime=tmp_victime->suivant;
				}
				tmp_victime->suivant=personne;
			}
		}
	}
	return a;
}	

void menuCrash(AVL* a){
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

void libererAVL(AVL* a){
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

void menuPlace(FILE *f){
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
	float proportion=((float)mort/total)*100;
	printf("%.2f%% des passagers avants sont décédées\n", proportion);
	proportion=((float)blesse_grave/total)*100;
	printf("%.2f%% des passagers avants sont gravement blessés\n", proportion);
	proportion=((float)blesse_leger/total)*100;
	printf("%.2f%% des passagers avants sont légerement blessés\n", proportion);	
	proportion=((float)indemne/total)*100;
	printf("%.2f%% des passagers avants s'en sont sortis indemne\n", proportion);
}
	



	
