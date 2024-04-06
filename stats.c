/**
 * Ce programme implémente les fonctions déclarées dans stats.h. Ce programme
 * s'occupe de la partie statistiques. 
 *
 *@author Bignoza Ephraim Mbelou
 */

//---------------------------//
//Inclusion des bibliothèques//
//--------------------------//


#include "stats.h"
#include "list.h"


//-----------------------------//
//Implémentation des fonctions//
//---------------------------//


struct NoeudMot* creerNoeudMot(const char* mot) {
	struct NoeudMot* nouveauNoeud = (struct NoeudMot*)malloc(sizeof(struct NoeudMot));
	if (nouveauNoeud == NULL) {
		printf ("Erreur lors de l'allocation de mémoire pour le noeud de mot\n");
		exit(EXIT_FAILURE);
	}
	strcpy(nouveauNoeud->mot, mot);
	nouveauNoeud->suivant = NULL;
	return nouveauNoeud;
}


void insererMot(struct NoeudMot** tete, const char* mot) {
	struct NoeudMot* nouveauNoeud = creerNoeudMot(mot);
	if (*tete == NULL) {
		*tete = nouveauNoeud;
	} else {
		struct NoeudMot* temp = *tete;
		while (temp->suivant != NULL) {
			temp = temp->suivant;
		}
		temp->suivant = nouveauNoeud;
	}
}

void libererNoeudMot(struct NoeudMot* tete) {
    struct NoeudMot* temp;
    while (tete != NULL) {
        temp = tete;
        tete = tete->suivant;
        free(temp);
    }
}



int MotExiste(struct NoeudMot* tete, const char* mot) {
	struct NoeudMot* actuel = tete;
	while (actuel != NULL) {
		if (strcmp(actuel->mot, mot) == 0) {
			return 1;
		}
		actuel = actuel->suivant;
	}
	return 0;
}

void compterMotsFichier(const char* filename, int* numMotUniques, int* numTotalMots) {
	FILE* file = fopen(filename, "r");
	if (file == NULL) {
		perror("Erreur lors de l'ouverture du fichier compter mots fichier.\n");
		exit(EXIT_FAILURE);
	}
	char ligne[MAX_NOM_LONGUEUR];
	struct NoeudMot* listeMot = NULL;
	while (fgets(ligne, sizeof(ligne), file) != NULL) {
		char* token = strtok(ligne, " \t\n");
		while (token != NULL) {
			(*numTotalMots)++;
			if(!MotExiste(listeMot, token)) {
				(*numMotUniques)++;
				insererMot(&listeMot, token);
			}
			token = strtok(NULL, " \t\n");
		}
	}
	fclose(file);
}

int compterLignesFichier(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        return -1; // Erreur lors de l'ouverture du fichier
    }

    int lignes = 0;
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        lignes++;
    }

    fclose(file);

    return lignes;
}


void compterLettres(const char* filename, int* lettreCompte) {
	FILE* file = fopen(filename, "r");
	if (file == NULL) {
		perror("Erreur lors de l'ouverture du fichier compter lettres.\n");
		exit(EXIT_FAILURE);
	}
	char c;
	while ((c = fgetc(file)) != EOF) {
		if (isalpha(c)) {
			c = tolower(c);
			lettreCompte[c - 'a']++;
		}
	}
	fclose(file);
}


char trouverLettreFrequente(int *lettreCompte) {
	int maxCompte = 0;
	char lettreFrequente = '\0';
	for (int i = 0; i < TAILLE_ALPHABET; i++) {
		if (lettreCompte[i] > maxCompte) {
			maxCompte = lettreCompte[i];
			lettreFrequente = 'a' + i;
		}
	}
	return lettreFrequente;
}


int compterCategories (const char* filename) {
	FILE* file = fopen(filename, "r");
	if (file == NULL) {
		perror ("Erreur lors de l'ouverture du fichier compter categories\n");
		exit(EXIT_FAILURE);
	}
	int categories = 0;
	char ligne[MAX_NOM_LONGUEUR];
	struct NoeudMot* listeCategorie = NULL;
	while (fgets(ligne, sizeof(ligne), file) != NULL) {
		char *ptr = ligne;
		while ((ptr = strchr(ptr,'[')) != NULL) {
			char* debut = ptr + 1;
			char* fin = strchr(debut,']');
			if (fin != NULL) {
				*fin = '\0';
				if (!MotExiste(listeCategorie, debut)){
					categories++;
					insererMot(&listeCategorie, debut);
				}
				ptr = fin + 1;
			} else {
				break;
			}
		}
	}
	fclose(file);
	return categories;
}




void compterRecettesParCategorie(const char* filename, struct CategorieStats* categorieStats, int* numbCategories) {
	FILE* file = fopen(filename, "r");
	if (file == NULL) {
		perror("Erreur lors de l'ouverture du fichier compter Recettes.\n");
		exit(EXIT_FAILURE);
	}
	char ligne[MAX_NOM_LONGUEUR];
	char* token;
	while (fgets(ligne, sizeof(ligne),file) != NULL) {
		token = strtok(ligne, "[]\n");
		while (token != NULL) {
			 if (strlen(token) > 0 && token[0] != ' ') {
				int trouvee = 0;
				for (int i = 0; i < *numbCategories; i++) {
				if (strcmp(categorieStats[i].categorie, token) == 0) {
					categorieStats[i].compte++;
					trouvee = 1;
					break;
				}
			}
			if (!trouvee) {
				strcpy(categorieStats[*numbCategories].categorie, token);
				categorieStats[*numbCategories].compte = 1;
				(*numbCategories)++;
			}
		}
		token = strtok(NULL,"[]\n");
	}
}
fclose (file);
}


char* trouverRecettePlusCategorie(struct CategorieStats* categorieStats, int numbCategories) {
	int maxCompte = 0;
	char *plusRecetteParCategorie = NULL;
	for (int i = 0; i < numbCategories; i++) {
		if (categorieStats[i].compte > maxCompte) {
			maxCompte = categorieStats[i].compte;
			plusRecetteParCategorie = categorieStats[i].categorie;
		}
	}
	return plusRecetteParCategorie;
}


void extraireNomRecette(const char* recetteComplete, char* nomRecette) {
	char* token = strtok((char*)recetteComplete,"[");
	if (token != NULL) {
		strcpy(nomRecette, token);
	}
}

char* trouverLongueRecette (const char* filename) {
	FILE* file = fopen(filename, "r");
	if (file == NULL) {
		perror("Erreur de l'ouverture du fichier trouverLong\n");
		exit(EXIT_FAILURE);
	}
	char longueRecette[MAX_NOM_LONGUEUR];
	int grandeLongueur = 0;
	char ligne[MAX_NOM_LONGUEUR];
	while (fgets(ligne, sizeof(ligne), file)) {
		int longueur = strlen(ligne);
		if (longueur > grandeLongueur) {
			grandeLongueur = longueur;
			strcpy(longueRecette, ligne);
		}
	}
	fclose(file);
	char* nomRecette =  (char*)malloc(MAX_NOM_LONGUEUR * sizeof(char));
	extraireNomRecette(longueRecette, nomRecette);
	return nomRecette;
}


void ecrireFichierStatistiques (const char* filename,int numLignes,int numMotsUniques, int numTotalMots, char lettreFrequente, int numCategories, int numRecettes
              , char* plusRecetteParCategorie, char* longueRecette) {
	FILE* file = fopen(filename, "w");
	if (file == NULL) {
		perror ("Erreur lores de l'ouverture du fichier de statistiques\n");
		exit(EXIT_FAILURE);
	}
	fprintf(file, "Statistiques du fichier d'entrée :\n");
	fprintf(file, "Nombre de lignes : %d\n", numLignes);
	fprintf(file, "Nombre de mots sans doublons : %d\n", numMotsUniques);
	fprintf(file, "Nombre de mots avec doublons : %d\n", numTotalMots);
	fprintf(file, "Lettre la plus fréquente : %c\n", lettreFrequente);
	fprintf(file, "Nombre de catégories : %d\n", numCategories);
        fprintf(file, "Nombre de recettes : %d\n", numRecettes);
        fprintf(file, "Catégorie avec le plus grand nombre de recettes : %s\n", plusRecetteParCategorie);
        fprintf(file, "Recette la plus longue : %s\n", longueRecette);
	fclose(file);
}






