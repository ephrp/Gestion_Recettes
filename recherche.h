#ifndef RECHERCHE_H
#define RECHERCHE_H

//-----------------------------//
// Déclaration des bibliothèques//
// -----------------------------//


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "list.h"
#include "stats.h"


//--------------------------//
// Prototype des fonctions//
//-------------------------//


/**
 * @brief Traite les arguments de la ligne de commande.
 *
 * @param argc Le nombre d'arguments de la ligne de commande.
 * @param argv Les arguments de la ligne de commande.
 * @param fichierEntree Pointeur vers une chaîne de caractères pour stocker le nom du fichier d'entrée.
 * @param fichierStatistiques Pointeur vers une chaîne de caractères pour stocker le nom du fichier de statistiques.
 *
 * Cette fonction analyse les arguments de la ligne de commande et extrait le nom du fichier d'entrée et, le cas échéant,
 * le nom du fichier de statistiques. Si le nombre d'arguments est inférieur à 2 ou s'il n'y a pas de fichier de statistiques
 * spécifié avec l'option "-S", la fonction affiche un message d'utilisation et quitte le programme avec un code d'erreur.
 */
void traiterArgumentsLigneCommande(int argc, char *argv[], const char** fichierEntree, const char** fichierStatistiques);



/**
 * @brief Calcule et écrit les statistiques à partir du fichier d'entrée.
 *
 * @param fichierEntree Le nom du fichier d'entrée à partir duquel les statistiques seront calculées.
 * @param fichierStatistiques Le nom du fichier dans lequel les statistiques seront écrites.
 *
 * Cette fonction calcule diverses statistiques à partir du fichier d'entrée spécifié, telles que le nombre de lignes,
 * le nombre de mots uniques, le nombre total de mots, la lettre la plus fréquente, etc. Elle écrit ensuite ces statistiques
 * dans un fichier spécifié, s'il est fourni. Si aucun fichier de statistiques n'est spécifié, les statistiques sont uniquement
 * affichées à la sortie standard.
 */
void calculerEtEcrireStatistiques(const char* fichierEntree, const char* fichierStatistiques);



/**
 * @brief Charge les données à partir du fichier d'entrée et permet à l'utilisateur d'effectuer des recherches.
 *
 * @param fichierEntree Le nom du fichier à partir duquel les données seront chargées.
 *
 * Cette fonction charge les données relatives aux plats à partir du fichier spécifié.
 * Elle permet ensuite à l'utilisateur d'entrer des critères de recherche pour rechercher des plats par catégorie ou par catégorie et mot-clé.
 * Lutilisateur peut entrer 'q' ou 'Q' pour quitter la recherche.
 */
void chargerDonneesEtRechercher(const char* fichierEntree);

#endif
