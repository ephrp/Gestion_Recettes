//----------------------------//
//Inclusion des bibliothèques//
//---------------------------//
#ifndef STATS_H
#define STATS_H
#define TAILLE_ALPHABET 26
#include "list.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <ctype.h>


//------------------------//
//Prototypes des fonctions//
//-----------------------//


/**
 * @struct Statistiques
 * @brief Structure contenant différentes statistiques sur un ensemble de données.
 *
 * Cette structure contient plusieurs champs représentant différentes statistiques sur un ensemble de données, telles que le nombre de lignes,
 * le nombre de mots uniques, la lettre la plus fréquente, etc.
 */
struct Statistiques {
       int numLignes;
       int numMotsUniques;
       int numTotalMots;
       char lettreFrequente;
       int numCategories;
       int numRecettes;
       char* plusRecetteParCategorie;
       char* longueRecette;
}; 


/**
 * @struct NoeudMot
 * @brief Structure représentant un noeud d'une liste chaînée de mots.
 *
 * Cette structure représente un noeud d'une liste chaînée de mots. Chaque noeud contient un mot ainsi qu'un pointeur
 * vers le noeud suivant dans la liste.
 */
struct NoeudMot {
	char mot[MAX_NOM_LONGUEUR];
	struct NoeudMot *suivant;
};


/**
 * @struct CategorieStats
 * @brief Structure représentant les statistiques d'une catégorie.
 *
 * Cette structure représente les statistiques d'une catégorie, comprenant le nom de la catégorie et le nombre
 * de recettes qu'elle contient.
 */
struct CategorieStats {
	char categorie[MAX_NOM_LONGUEUR];
	int compte;
};

/**
 * @brief Crée un nouveau nœud pour stocker un mot.
 *
 * @param mot Le mot à stocker dans le nœud.
 * @return Un pointeur vers le nouveau nœud créé.
 *
 * Cette fonction crée un nouveau nœud pour stocker un mot donné. Le nœud contiendra une copie du mot passé en paramètre.
 * Elle renvoie un pointeur vers le nouveau nœud créé.
 */
struct NoeudMot* creerNoeudMot(const char* mot);


/**
 * @brief Insère un nouveau mot dans une liste chaînée de mots.
 *
 * @param tete Un pointeur vers un pointeur vers le premier nœud de la liste.
 * @param mot Le mot à insérer dans la liste.
 *
 * Cette fonction insère un nouveau mot dans une liste chaînée de mots. Si le mot existe déjà dans la liste, il n'est pas inséré à nouveau.
 * Sinon, un nouveau nœud contenant une copie du mot est créé et inséré au début de la liste.
 */
void insererMot(struct NoeudMot** tete, const char* mot);


void libererNoeudMot(struct NoeudMot* tete);


/**
 * @brief Vérifie si un mot existe déjà dans une liste chaînée de mots.
 *
 * @param tete Un pointeur vers le premier nœud de la liste.
 * @param mot Le mot à rechercher dans la liste.
 * @return 1 si le mot existe dans la liste, 0 sinon.
 *
 * Cette fonction parcourt une liste chaînée de mots et vérifie si un mot donné existe déjà dans la liste.
 * Si le mot est trouvé, la fonction renvoie 1, sinon elle renvoie 0.
 */
int MotExiste(struct NoeudMot* tete, const char* mot);


/**
 * @brief Compte le nombre total de mots et de mots uniques dans un fichier.
 *
 * @param filename Le nom du fichier à analyser.
 * @param numMotUniques Un pointeur vers une variable pour stocker le nombre de mots uniques.
 * @param numTotalMots Un pointeur vers une variable pour stocker le nombre total de mots.
 *
 * Cette fonction parcourt un fichier texte pour compter le nombre total de mots et le nombre de mots uniques.
 * Les résultats sont stockés dans les variables pointées par les paramètres `numMotUniques` et `numTotalMots`.
 */
void compterMotsFichier(const char* filename, int* numMotUniques, int* numTotalMots);


/**
 * @brief Compte le nombre d'occurrences de chaque lettre dans un fichier.
 *
 * @param filename Le nom du fichier à analyser.
 * @param lettreCompte Un tableau pour stocker le nombre d'occurrences de chaque lettre.
 *
 * Cette fonction parcourt un fichier texte pour compter le nombre d'occurrences de chaque lettre de l'alphabet.
 * Les résultats sont stockés dans le tableau `lettreCompte`, où l'indice 0 représente le nombre d'occurrences de 'a',
 * l'indice 1 représente le nombre d'occurrences de 'b', et ainsi de suite jusqu'à 'z'.
 */
void compterLettres (const char* filename, int* lettreCompte);


/**
 * @brief Compte le nombre de lignes dans un fichier.
 *
 * @param filename Le nom du fichier à analyser.
 * @return Le nombre de lignes dans le fichier, ou -1 en cas d'erreur.
 *
 * Cette fonction parcourt le fichier spécifié et compte le nombre de lignes qu'il contient.
 * Elle retourne ce nombre si la lecture du fichier se déroule avec succès.
 * En cas d'erreur lors de l'ouverture ou de la lecture du fichier, la fonction retourne -1.
 */
int compterLignesFichier(const char* filename);


/**
 * @brief Trouve la lettre la plus fréquente dans un tableau de comptage de lettres.
 *
 * @param lettreCompte Le tableau contenant les comptages de chaque lettre.
 * @return La lettre la plus fréquente dans le tableau.
 *
 * Cette fonction prend un tableau de comptage de lettres en entrée et retourne la lettre
 * qui apparaît le plus souvent. Le tableau de comptage de lettres doit être de taille 26,
 * chaque élément correspondant au nombre d'occurrences de la lettre correspondante ('a' à 'z').
 */
char trouverLettreFrequente(int* lettreCompte);


/**
 * @brief Compte le nombre de catégories uniques dans un fichier.
 *
 * @param filename Le nom du fichier à lire.
 * @return Le nombre de catégories uniques dans le fichier.
 *
 * Cette fonction ouvre le fichier spécifié et compte le nombre de catégories uniques présentes
 * dans le fichier. Une catégorie est définie comme étant un mot entre crochets '[' et ']'.
 * Les catégories sont considérées comme uniques si elles n'ont pas été rencontrées précédemment
 * lors du parcours du fichier. Si le fichier ne peut pas être ouvert ou s'il y a des problèmes
 * lors de la lecture, cette fonction peut retourner une valeur indéterminée.
 */
int compterCategories(const char* filename);


/**
 * @brief Compte le nombre de recettes par catégorie dans un fichier.
 *
 * @param filename Le nom du fichier à lire.
 * @param categorieStats Un tableau de structures CategorieStats pour stocker les statistiques par catégorie.
 * @param numbCategories Un pointeur vers un entier pour stocker le nombre de catégories trouvées.
 *
 * Cette fonction ouvre le fichier spécifié et parcourt chaque ligne pour compter le nombre de recettes
 * par catégorie. Les catégories sont extraites des lignes du fichier qui sont entre crochets '[' et ']'.
 * Les statistiques sont stockées dans le tableau categorieStats et le nombre de catégories est stocké dans
 * numbCategories. Si le fichier ne peut pas être ouvert ou s'il y a des problèmes lors de la lecture, cette
 * fonction peut avoir un comportement indéterminé.
 */
void compterRecettesParCategorie(const char* filename, struct CategorieStats* categorieStats, int* numbCategories);



/**
 * @brief Trouve la catégorie avec le plus grand nombre de recettes.
 *
 * @param categorieStats Un tableau de structures CategorieStats contenant les statistiques par catégorie.
 * @param numbCategories Le nombre total de catégories.
 * @return Le nom de la catégorie avec le plus grand nombre de recettes.
 *
 * Cette fonction parcourt le tableau de statistiques des catégories pour trouver celle avec le plus grand
 * nombre de recettes. Si plusieurs catégories ont le même nombre maximal de recettes, seule la première
 * trouvée sera retournée. Si le tableau de statistiques est vide ou si le nombre de catégories est 0, la
 * fonction renvoie NULL.
 */
char* trouverRecettePlusCategorie(struct CategorieStats* categorieStats, int numbCategories);


/**
 * @brief Extrait le nom d'une recette à partir d'une chaîne de caractères de recette complète.
 *
 * @param recetteComplete La chaîne de caractères complète représentant une recette.
 * @param nomRecette Un tableau de caractères dans lequel le nom de la recette sera stocké.
 *
 * Cette fonction extrait le nom d'une recette à partir d'une chaîne de caractères complète représentant
 * la recette entière.
 */
void extraireNomRecette(const char* recetteComplette, char* nomRecette);


/**
 * @brief Trouve la recette la plus longue dans un fichier de recettes.
 *
 * @param filename Le nom du fichier contenant les recettes.
 * @return Un pointeur vers une chaîne de caractères représentant la recette la plus longue.
 *
 * Cette fonction parcourt un fichier de recettes et trouve la recette la plus longue en termes de nombre de caractères.
 * Elle retourne un pointeur vers une chaîne de caractères représentant cette recette.
 */
char* trouverLongueRecette (const char *filename);


/**
 * @brief Écrit les statistiques dans un fichier.
 *
 * @param filename Le nom du fichier dans lequel écrire les statistiques.
 * @param numLignes Le nombre de lignes dans le fichier d'entrée.
 * @param numMotsUniques Le nombre de mots uniques dans le fichier d'entrée.
 * @param numTotalMots Le nombre total de mots dans le fichier d'entrée.
 * @param lettreFrequente La lettre la plus fréquente dans le fichier d'entrée.
 * @param numCategories Le nombre de catégories dans le fichier d'entrée.
 * @param numRecettes Le nombre total de recettes dans le fichier d'entrée.
 * @param plusRecetteParCategorie La catégorie avec le plus grand nombre de recettes.
 * @param longueRecette La recette la plus longue dans le fichier d'entrée.
 *
 * Cette fonction écrit les statistiques fournies dans un fichier spécifié. Les statistiques incluent le nombre de lignes,
 * le nombre de mots uniques, le nombre total de mots, la lettre la plus fréquente, le nombre de catégories, le nombre
 * total de recettes, la catégorie avec le plus grand nombre de recettes et la recette la plus longue. Les données sont
 * écrites dans le fichier au format spécifié pour permettre une lecture facile.
 */
void ecrireFichierStatistiques (const char* filename,int numLignes,int numMotsUniques, int numTotalMots, char lettreFrequente, int numCategories, int numRecettes,
	       char* plusRecetteParCategorie, char* longueRecette);


#endif
