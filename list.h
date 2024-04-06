#ifndef LIST_H
#define LIST_H
#define MAX_NOM_LONGUEUR 1000
#define MAX_TAGS 1000
//--------------------------//
//Inclusion des bibliothèques//
//---------------------------//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

//---------------------//
//Declaration des types//
//---------------------//

/**
 * Structure représentant un plat ou une recette.
 *
 * Cette structure contient les informations suivantes :
 * - nom : Le nom du plat ou de la recette.
 * - tags : Les tags ou catégories associés au plat ou à la recette.
 * - num_tags : Le nombre de tags associés.
 * - suivant : Un pointeur vers le plat ou la recette suivant(e) dans la liste chaînée.
 */
struct plat {
	char nom[MAX_NOM_LONGUEUR];
	char tags[MAX_TAGS][MAX_NOM_LONGUEUR];
	int num_tags;
	struct plat* suivant;
};


//------------------------//
// Prototype des fonctions//
// ----------------------//

/**
 * Crée et initialise un nouveau plat avec les informations spécifiées.
 *
 * @param nom Le nom du plat.
 * @param tags Les tags ou catégories associés au plat.
 * @param num_tags Le nombre de tags associés au plat.
 * @return Un pointeur vers le nouveau plat créé, ou NULL en cas d'échec.
 */
struct plat* creerPlat (char nom[MAX_NOM_LONGUEUR], char tags[MAX_TAGS][MAX_NOM_LONGUEUR], int num_tags);



/**
 * Insère un nouveau plat dans la liste chaînée de plats à la tête de la liste.
 *
 * @param tete Un pointeur vers un pointeur vers la tête de la liste chaînée de plats.
 * @param nouveauPlat Un pointeur vers le nouveau plat à insérer.
 */
void insererPlat (struct plat** tete, struct plat* nouveauPlat);



/**
 * Libère la mémoire allouée pour une liste chaînée de plats.
 *
 * @param tete Un pointeur vers la tête de la liste chaînée de plats à libérer.
 */
void libererPlats(struct plat* tete);


/**
 * Charge les données de plats à partir d'un fichier dans la liste chaînée.
 *
 * @param filename Le nom du fichier à partir duquel charger les données.
 * @param tete Un pointeur vers la tête de la liste chaînée où stocker les données chargées.
 */
void chargerDonneesFichier (const char* filename, struct plat** tete);


/**
 * Compare deux noms de plats pour une utilisation dans la fonction de tri qsort().
 *
 * @param a Pointeur vers le premier nom de plat.
 * @param b Pointeur vers le deuxième nom de plat.
 * @return Un entier négatif si le premier nom est inférieur au deuxième, un entier positif si le premier nom est supérieur au deuxième, 0 s'ils sont égaux.
 */
int comparerNom (const void* a, const void* b);


/**
 * Trie un tableau de noms de plats dans l'ordre alphabétique.
 *
 * @param nomPlats Tableau de pointeurs vers les noms de plats à trier.
 * @param numPlats Nombre de noms de plats dans le tableau.
 */
void trierNomPlats (char** nomPlats, int numPlats);



/**
 * Recherche et affiche les plats appartenant à une catégorie donnée.
 *
 * @param tete Pointeur vers le début de la liste des plats.
 * @param categorie Catégorie à rechercher.
 */
void rechercherParCategorie (struct plat* tete, const char* categorie);



/**
 * Recherche et affiche les plats appartenant à une catégorie donnée et contenant un mot-clé donné.
 *
 * @param tete Pointeur vers le début de la liste des plats.
 * @param categorie Catégorie à rechercher.
 * @param motCle Mot-clé à rechercher dans les plats de la catégorie spécifiée.
 */
void rechercherParCategorieEtMotCle (struct plat* tete, const char* categorie, const char* motCle);


/**
 * Compte le nombre de mots dans une phrase donnée.
 *
 * @param phrase La phrase dans laquelle compter les mots.
 * @return Le nombre de mots dans la phrase.
 */
int compterNombreMots(const char *phrase);

#endif
