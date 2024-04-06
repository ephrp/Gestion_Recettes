/**
 * Ce programme s'occupe de la partie de tout ce qui est liste chainee. Toutes les taches 
 * sur les plats sont realisees telles que la création de plat, l'insertion, les types de
 * recherches, la liberation de memoire , la fonction de tri par ordre alphabetique etc...
 * En gros tout ce qui est possible à faire sur les plats (recettes) et categories sont realisées 
 * dans cette partie.
 *
 * @author Bignoza Ephraim Mbelou
 *
 */

//--------------------//
//Inclusion d'en tete//
//------------------//

#include "list.h"


//----------------------------//
//Implémentation des fonctions//
//---------------------------//

struct plat* creerPlat(char nom[MAX_NOM_LONGUEUR], char tags[MAX_TAGS][MAX_NOM_LONGUEUR], int num_tags){
	struct plat* nouveauPlat = (struct plat*)malloc(sizeof(struct plat));

	if (nouveauPlat == NULL) {
		printf("Allocation de mémoire a échoué\n");
		exit(EXIT_FAILURE);
	}
	strcpy(nouveauPlat->nom, nom);
	nouveauPlat->num_tags = num_tags;
	for (int i = 0; i < num_tags; i++) {
		strcpy(nouveauPlat->tags[i], tags[i]);
	}
	nouveauPlat->suivant = NULL;
	return nouveauPlat;
}


void insererPlat(struct plat** tete, struct plat* nouveauPlat) {
	if (*tete == NULL) {
		*tete = nouveauPlat;
	} else {
		struct plat* temp = *tete;
		while (temp->suivant != NULL) {
			temp = temp->suivant;
		}
		temp->suivant = nouveauPlat;
	}
}


void libererPlats(struct plat* tete) {
	struct plat* temp;
	while (tete != NULL) {
		temp = tete;
		tete = tete->suivant;
		free(temp);
	}
}



void chargerDonneesFichier( const char* filename, struct plat** tete) {
	FILE* file = fopen(filename, "r");
	if (file == NULL) {
		perror("Erreur lors de l'ouverture du fichier.\n");
		exit(EXIT_FAILURE);
	}
	char ligne[1000];
	while (fgets(ligne, sizeof(ligne), file)) {
		char nom[MAX_NOM_LONGUEUR];
		char tags[MAX_TAGS][MAX_NOM_LONGUEUR];
		int num_tags = 0;
		char* token = strtok(ligne, "[]\n");
		strcpy(nom, token);
		while ((token = strtok(NULL, "[]\n")) != NULL && num_tags < MAX_TAGS) {
			strcpy(tags[num_tags++], token);
		}
		struct plat* nouveauPlat = creerPlat(nom, tags, num_tags);
		insererPlat(tete, nouveauPlat);
	}
	fclose(file);
}


int comparerNom( const void* a, const void* b) {
	return strcmp(*(const char**)a, *(const char**)b);
}


void trierNomPlats (char** nomPlats, int numPlats) {
	qsort(nomPlats, numPlats, sizeof(char*), comparerNom);
}


void rechercherParCategorie (struct plat* tete, const char* categorie) {
	struct plat* temp = tete;
	char* nomPlats[1000];
	int numPlats = 0;
	while (temp != NULL) {
		for (int i = 0; i < temp->num_tags; i++) {
			if (strcasecmp(temp->tags[i], categorie) == 0) {
				nomPlats[numPlats++] = temp->nom;
                                break;
			}
		}
		temp = temp->suivant;
	}
	trierNomPlats(nomPlats, numPlats);
	for (int i = 0; i < numPlats; i++) {
		printf ("%s\n", nomPlats[i]);
	}
	if (numPlats == 0) {
		printf ("Catégorie inexistante.\n");
	}
}


void rechercherParCategorieEtMotCle (struct plat* tete, const char* categorie, const char* motCle){
	struct plat* temp = tete;
	int trouve = 0;
	while (temp != NULL) {
		int categorieTrouvee = 0;
		for (int i = 0; i < temp->num_tags; i++) {
			if (strcasecmp(temp->tags[i], categorie) == 0) {
				categorieTrouvee = 1;
				break;
			}
		}
		if (categorieTrouvee && strstr(temp->nom, motCle) != NULL) {
			printf ("%s\n", temp->nom);
			trouve = 1;
		}
		temp = temp->suivant;
	}
	if (!trouve) {
		printf("Aucun résultat trouvé.\n");
	}
}



int compterNombreMots (const char* phrase) {
	int comptesMot = 0;
	int longueur = strlen(phrase);
	int estMot = 0;
	for (int i = 0; i < longueur; i++) {
		if (!isspace(phrase[i]) && !ispunct(phrase[i])){
			if (!estMot) {
				comptesMot++;
				estMot = 1;
			}
		} else {
			estMot = 0;
		}
	}

	return comptesMot;
}



