#include"main.h"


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
		int age=year-birth_year;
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
		printf("Homme Conducteur : %d\n",liste->tab[0][0]);
        printf("Homme Passager   : %d\n",liste->tab[0][1]);
        printf("Homme Pieton     : %d\n",liste->tab[0][2]);
		printf("Femme Conducteur : %d\n",liste->tab[1][0]);
        printf("Femme Passager   : %d\n",liste->tab[1][1]);
        printf("Femme Pieton     : %d\n",liste->tab[1][2]);
		printf("Non renseigne Conducteur : %d\n",liste->tab[2][0]);
		printf("Non renseigne Passager   : %d\n",liste->tab[2][1]);
		printf("Non renseigne Pieton     : %d\n",liste->tab[2][2]);
		liste=liste->suivant;
    }
}


void afficherStatistiques(Age liste,int sexe,int type){
    	int tranche[21]={0};
	int total=0;
	while(liste!=NULL){
		int indice=liste->age/5;
		if(sexe==-1 && type==-1){
            		for(int i=0;i<3;i++){
                		for(int j=0;j<3;j++){
                    			tranche[indice]+=liste->tab[i][j];
                		}
            		}
        	}

        else if(sexe==-1){
            	for(int i=0;i<3;i++){
        			tranche[indice]+=liste->tab[i][type];
				}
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


void afficherPyramideAge(Age liste, int sexe, int type){
    int tranche[21] = {0};
    int total = 0;
    int max = 0;
    while(liste != NULL){
        int indice = liste->age/5;
        if(indice >= 0 && indice < 21){
            for(int i = 0; i < 3; i++){
                for(int j = 0; j < 3; j++){
                    if((sexe == -1 || sexe == i) &&
                       (type == -1 || type == j)){

                        tranche[indice] += liste->tab[i][j];
                    }
                }
            }
        }

        liste = liste->suivant;
    }

    // Calculer le total et la valeur maximale
    for(int i = 0; i < 21; i++){

        total += tranche[i];

        if(tranche[i] > max){
            max = tranche[i];
        }
    }

    if(total == 0){
        printf("\nAucune personne ne correspond aux filtres.\n");
        return;
    }

    printf("\n========== PYRAMIDE DES AGES ==========\n\n");

    // Afficher les tranches et leurs barres
    for(int i = 0; i < 21; i++){

        if(tranche[i] > 0){

            float pourcentage = 100.0 * tranche[i] / total;

            // Longueur de la barre, sur 40 caractères maximum
            int longueur = (tranche[i] * 40) / max;

            printf("%2d-%2d ans | ", i * 5, i * 5 + 4);

            for(int j = 0; j < longueur; j++){
                printf("#");
            }

            printf(" %d personnes (%.2f%%)\n",
                   tranche[i], pourcentage);
        }
    }

    printf("\n=======================================\n");
}

void menuAge(Age liste){
    	int sexe;
    	int type;
	printf("Sexe ?\n");
    	printf("-1 : Tous\n");
    	printf("0 : Homme\n");
    	printf("1 : Femme\n");
    	scanf("%d",&sexe);
    	while(sexe<-1 || sexe>1){
        	printf("Choix invalide, recommence : ");
        	scanf("%d",&sexe);
    	}
	printf("\n");
	printf("Type ?\n");
    	printf("-1 : Tous\n");
    	printf("0 : Conducteur\n");
    	printf("1 : Passager\n");
    	printf("2 : Pieton\n");
    	if(scanf("%d",&type)!=1){
    		printf("Erreur lors de la récupération de la valeur\n");
    		exit(-9);
    	}
    	while(type<-1 || type>2){
        	printf("Choix invalide, recommence : ");
        	if(scanf("%d",&type)!=1){
        		printf("Erreur lors de la récupération de la valeur\n");
        		exit(-10);
        	}
    	}
	afficherStatistiques(liste,sexe,type);
}


void libererListe(Age liste){
	Age tmp;
	while(liste != NULL){
        	tmp = liste;
        	liste = liste->suivant;
        	free(tmp);
    	}
}

AVL* creerAVL(vehicule* a, char* c){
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
	tmp->vehicule=v;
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

AVL* insertAVL(AVL* a, char c, int *h){
	if(a==NULL){
		*h=1;
		return creerAVL(NULL,c);
	}
	else if(int(c)<int(a->cle)){
		a->fg=insertAVL(a->fg, c, h);
		*h=-(*h);
	}
	else if(int(c)>int (a->cle)){
		a->fd=insertAVL(a->fd,c,h);
	}
	else{
		*h=0;
		return a;
	}
	if(*h!=0){
		a->equilibre+=*h;
		a=equilibrageAVL(a);
		if(a->equilibre==0){
			*h=0;
		}
		else{
			*h=1;
		}
	}
	return a;
}

AVL* rotationDroite(AVL* a){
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
	if(a>b && a>c){
		return a;
	}
	else if(b>a && b>c){
		return b;
	}
	else{
		return c;
	}
}

int min(int a, int b, int c){
	if(a<b && a<c){
		return a;
	}
	else if(b<a && b<c){
		return b;
	}
	else{
		return c;
	}
}
	
	
AVL* equilibrage(AVL* a){
	if(a->equilibre==-2){
		if(a->fg->equilibre==1){
			a=doubleRotationDroita(a);
		}
		else{
			a=rotationDroite(a);
		}
	}
	if(a->equilibre==2){
		if(a->fd->equilibre==-1){
			a=doubleRotationGauche(a);
		}
		else{
			a=rotationGauche(a);
		}
	}
	return a;
}

AVL* rechercheAVL(AVL* a, int id){
	if(a==NULL){
		return NULL;
	}
	else{
		if(int(a->cle)<id){
			return recherche(a->fd,id);
		}
		else if(int(a->cle)>id){
			return recherche(a->fg,id);
		}
		else{
			return a;
		}
	}
}
	


AVL* remplirAVL(AVL* a, FILE *f){
	char ligne[300];				//Pour sauter la première ligne qu'il ne faut pas prendre
	fgets(ligne,300,f);
	int year, collision, vehicule, location, user_type, severity, gender, birth_year, purpose, h;
	while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&year, &collision, &vehicule,&location, &user_type, &severity, &gender, &birth_year, &purpose)==9){
		AVL* tmp_accident=rechercheAVL(a,total);
		int age=year-birth_year;
		char debut=(char)year;
		char fin=(char)collision;
		char total=debut+fin; 					
		if(tmp_accident==NULL){
			a=insertAVL(a,total,&h);
			victime* personne=creerVictime(gender,age,user_type,severity); 
			vehicule* liste_vehicule=creerVehicule(vehicule,purpose,personne);
			a->accident=liste_vehicule;
		}
		else{
			vehicule* tmp_vehicule=a->accident;
				
		}
		





	
