/**
 * Ce programme implémente les fonctions de recherche.h.
 * Cette partie gère les fonctions qui seront appelées dans la fonction main.Elle 
 * traite les arguments en ligne de commandes , calcule et écrit les statistiques dans 
 * un fichier statistiques et charge les données du fichier d'entrée. En gros c'est la 
 * partie principale du logiciel.
 *
 *@author Bignoza Ephraim Mbelou 
 */

#include "recherche.h"


//-----------------------------//
// Implémentation des fonctions//
// ---------------------------//


void traiterArgumentsLigneCommande(int argc, char *argv[], const char** fichierEntree, const char** fichierStatistiques){
        if (argc < 2) {
                printf ("USAGE: %s <filename> [-S <stats-filename>]\n", argv[0]);
                exit(EXIT_FAILURE);
        }
        *fichierEntree = argv[1];
        if (argc == 4 && strcmp(argv[2], "-S") == 0) {
                *fichierStatistiques = argv[3];
        }
}

void calculerEtEcrireStatistiques(const char* fichierEntree, const char* fichierStatistiques) {
        int numCategories = compterCategories(fichierEntree);
        int numMotUniques = 0;
        int numTotalMots = 0;
        compterMotsFichier(fichierEntree, &numMotUniques, &numTotalMots);
        char* longueRecette = trouverLongueRecette(fichierEntree);
        int numbCategories = 0;
        struct CategorieStats categorieStats[MAX_TAGS];
        compterRecettesParCategorie(fichierEntree, categorieStats, &numbCategories);
        char* plusRecetteParCategorie = trouverRecettePlusCategorie(categorieStats, numbCategories);
        int numLignes = compterLignesFichier(fichierEntree);
        if (numLignes == -1) {
                printf ("Erreur lors de la lecture du fichier %s\n", fichierEntree);
                exit(EXIT_FAILURE);
        }
        int lettreCompte[TAILLE_ALPHABET] = {0};
        compterLettres(fichierEntree, lettreCompte);
        char lettreFrequente = trouverLettreFrequente(lettreCompte);

        int numRecettes = compterLignesFichier(fichierEntree);
        printf("Nombre de lignes dans le fichier d'entrée : %d\n", numLignes);
        printf("Nombre de mots sans doublons : %d\n", numMotUniques);
        printf("Nombre de mots avec doublons : %d\n", numTotalMots);
        printf("Lettre la plus fréquente : %c\n", lettreFrequente);
        printf("Nombre de catégories : %d\n", numCategories);
        printf("Nombre de recettes : %d\n", numRecettes);
        printf("Catégorie avec le plus grand nombre de recettes : %s\n", plusRecetteParCategorie);
        printf("Recette la plus longue : %s\n", longueRecette);
        if (fichierStatistiques != NULL) {
            ecrireFichierStatistiques (fichierStatistiques, numLignes, numMotUniques,  numTotalMots, lettreFrequente, numCategories,  numRecettes,
                plusRecetteParCategorie, longueRecette);
            printf("Statistiques écrites dans le fichier %s\n", fichierStatistiques);
        }
}

void chargerDonneesEtRechercher(const char* fichierEntree){
        struct plat* donnees = NULL;
        chargerDonneesFichier(fichierEntree, &donnees);
       char entreeUtilisateur[MAX_NOM_LONGUEUR];
        char* categorie;
        char* motCle;
        while(1) {
                printf ("Entrer votre critère de recherche ou 'q/Q' pour quitter : ");
                fgets(entreeUtilisateur, sizeof(entreeUtilisateur), stdin);
                entreeUtilisateur[strcspn(entreeUtilisateur, "\n")] = '\0';
                if (tolower(entreeUtilisateur[0]) == 'q') {
                        printf ("Au revoir !\n");
                        break;
                }
                int numMots = compterNombreMots(entreeUtilisateur);
                categorie = strtok(entreeUtilisateur, " ");
                motCle = strtok(NULL, "");
                int categorieExiste = 0;
                struct plat* temp = donnees;
                while (temp != NULL) {
                        for (int i = 0; i < temp->num_tags; i++) {
                                if (strcasecmp(temp->tags[i], categorie) == 0) {
                                        categorieExiste = 1;
                                        break;
                                }
                        }
                        temp = temp->suivant;
                }
                if (!categorieExiste) {
                        printf ("Categorie inexistante.\n");
                        continue;
                }
        if (categorie != NULL) {
           if (numMots == 1) {
           rechercherParCategorie(donnees, categorie);
           } else if (numMots == 2 && motCle != NULL) {
        rechercherParCategorieEtMotCle(donnees, categorie, motCle);
           } else {
           printf ("Recherche invalide.\n");
           }
        } else {
     printf ("Recherche invalide.\n");
        }
        }
libererPlats(donnees);
}

