#include "crash.h"



void modeCRASH(FILE *f){
	AVL* a=NULL;
	a=remplirAVL(a,f);
	menuCrash(a);
	libererAVL(a);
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
