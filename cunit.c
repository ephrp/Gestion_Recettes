#include <stdio.h>
#include <stdlib.h>
#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include "list.h"
#include "list.c"
#include "stats.h"
#include "stats.c"
#include "recherche.h"
#include "recherche.c"

void test_creerPlat(void) {
    char nom[MAX_NOM_LONGUEUR] = "Plat de test";
    char tags1[MAX_TAGS][MAX_NOM_LONGUEUR] = {"tag1", "tag2"};
    char tags2[MAX_TAGS][MAX_NOM_LONGUEUR] = {"tag3", "tag4"};
    char tags3[MAX_TAGS][MAX_NOM_LONGUEUR] = {"tag5", "tag6"};
    int num_tags = 2;

    struct plat* plat1 = creerPlat(nom, tags1, num_tags);
    struct plat* plat2 = creerPlat(nom, tags2, num_tags);
    struct plat* plat3 = creerPlat(nom, tags3, num_tags);

    // Vérifier si le plat a été correctement créé
    CU_ASSERT_PTR_NOT_NULL(plat1);
    CU_ASSERT_STRING_EQUAL(plat1->nom, nom);
    CU_ASSERT_EQUAL(plat1->num_tags, num_tags);
    CU_ASSERT_STRING_EQUAL(plat1->tags[0], "tag1");
    CU_ASSERT_STRING_EQUAL(plat1->tags[1], "tag2");
    CU_ASSERT_PTR_NULL(plat1->suivant);

    // Nettoyer la mémoire allouée pour les plats
    free(plat1);
    free(plat2);
    free(plat3);
}

void test_insererPlat(void) {
    // Créer quelques plats de test
    char nom1[MAX_NOM_LONGUEUR] = "Plat 1";
    char tags1[MAX_TAGS][MAX_NOM_LONGUEUR] = {"tag1", "tag2"};
    int num_tags = 2;
    struct plat* plat1 = creerPlat(nom1, tags1, num_tags);

    char nom2[MAX_NOM_LONGUEUR] = "Plat 2";
    char tags2[MAX_TAGS][MAX_NOM_LONGUEUR] = {"tag3", "tag4"};
    struct plat* plat2 = creerPlat(nom2, tags2, num_tags);

    char nom3[MAX_NOM_LONGUEUR] = "Plat 3";
    char tags3[MAX_TAGS][MAX_NOM_LONGUEUR] = {"tag5", "tag6"};
    struct plat* plat3 = creerPlat(nom3, tags3, num_tags);

    struct plat* tete = NULL; // Liste initialement vide

    // Insérer les plats dans la liste
    insererPlat(&tete, plat1);
    insererPlat(&tete, plat2);
    insererPlat(&tete, plat3);

    // Vérifier si les plats ont été insérés correctement
    CU_ASSERT_PTR_NOT_NULL(tete);
    CU_ASSERT_STRING_EQUAL(tete->nom, nom1);
    CU_ASSERT_EQUAL(tete->num_tags, num_tags);
    CU_ASSERT_STRING_EQUAL(tete->tags[0], "tag1");
    CU_ASSERT_STRING_EQUAL(tete->tags[1], "tag2");

    CU_ASSERT_PTR_NOT_NULL(tete->suivant);
    CU_ASSERT_STRING_EQUAL(tete->suivant->nom, nom2);
    CU_ASSERT_EQUAL(tete->suivant->num_tags, num_tags);
    CU_ASSERT_STRING_EQUAL(tete->suivant->tags[0], "tag3");
    CU_ASSERT_STRING_EQUAL(tete->suivant->tags[1], "tag4");

    CU_ASSERT_PTR_NOT_NULL(tete->suivant->suivant);
    CU_ASSERT_STRING_EQUAL(tete->suivant->suivant->nom, nom3);
    CU_ASSERT_EQUAL(tete->suivant->suivant->num_tags, num_tags);
    CU_ASSERT_STRING_EQUAL(tete->suivant->suivant->tags[0], "tag5");
    CU_ASSERT_STRING_EQUAL(tete->suivant->suivant->tags[1], "tag6");

    // Nettoyer la mémoire allouée pour les plats
    libererPlats(tete);
}


void test_comparerNom(void) {
    const char* nom1 = "Plat1";
    const char* nom2 = "Plat2";

    // Créer un tableau de pointeurs vers les noms
    const char* noms[] = {nom2, nom1};

    // Trier le tableau en utilisant comparerNom
    qsort(noms, 2, sizeof(const char*), comparerNom);

    // Vérifier si les noms sont correctement triés
    CU_ASSERT_STRING_EQUAL(noms[0], nom1);
    CU_ASSERT_STRING_EQUAL(noms[1], nom2);
}

void test_trierNomPlats(void) {
    // Créer un tableau de noms de plats à trier
    char* noms[] = {"Plat3", "Plat1", "Plat2"};
    int numPlats = 3;

    // Trier le tableau de noms de plats
    trierNomPlats(noms, numPlats);

    // Vérifier si les noms de plats sont correctement triés
    CU_ASSERT_STRING_EQUAL(noms[0], "Plat1");
    CU_ASSERT_STRING_EQUAL(noms[1], "Plat2");
    CU_ASSERT_STRING_EQUAL(noms[2], "Plat3");
}

void test_rechercherParCategorie(void) {
    // Créer une liste de plats de test
    char nom1[MAX_NOM_LONGUEUR] = "Plat 1";
    char tags1[MAX_TAGS][MAX_NOM_LONGUEUR] = {"tag1", "tag2"};
    int num_tags1 = 2;
    struct plat* plat1 = creerPlat(nom1, tags1, num_tags1);

    char nom2[MAX_NOM_LONGUEUR] = "Plat 2";
    char tags2[MAX_TAGS][MAX_NOM_LONGUEUR] = {"tag3", "tag4"};
    int num_tags2 = 2;
    struct plat* plat2 = creerPlat(nom2, tags2, num_tags2);

    char nom3[MAX_NOM_LONGUEUR] = "Plat 3";
    char tags3[MAX_TAGS][MAX_NOM_LONGUEUR] = {"tag5", "tag6"};
    int num_tags3 = 2;
    struct plat* plat3 = creerPlat(nom3, tags3, num_tags3);

    struct plat* tete = NULL; // Liste initialement vide

    // Insérer les plats dans la liste
    insererPlat(&tete, plat1);
    insererPlat(&tete, plat2);
    insererPlat(&tete, plat3);

    // Appeler la fonction à tester pour rechercher une catégorie existante
    printf("Plats de la catégorie 'tag2':\n");
    rechercherParCategorie(tete, "tag2");

    // Appeler la fonction à tester pour rechercher une catégorie inexistante
    printf("\nPlats de la catégorie 'tag7':\n");
    rechercherParCategorie(tete, "tag7");

    // Nettoyer la mémoire allouée pour les plats
    libererPlats(tete);
}

void test_rechercherParCategorieEtMotCle(void) {
    // Créer une liste de plats de test
    char nom1[MAX_NOM_LONGUEUR] = "Plat 1";
    char tags1[MAX_TAGS][MAX_NOM_LONGUEUR] = {"tag1", "tag2"};
    int num_tags1 = 2;
    struct plat* plat1 = creerPlat(nom1, tags1, num_tags1);

    char nom2[MAX_NOM_LONGUEUR] = "Plat 2";
    char tags2[MAX_TAGS][MAX_NOM_LONGUEUR] = {"tag3", "tag4"};
    int num_tags2 = 2;
    struct plat* plat2 = creerPlat(nom2, tags2, num_tags2);

    char nom3[MAX_NOM_LONGUEUR] = "Plat 3";
    char tags3[MAX_TAGS][MAX_NOM_LONGUEUR] = {"tag5", "tag6"};
    int num_tags3 = 2;
    struct plat* plat3 = creerPlat(nom3, tags3, num_tags3);

    struct plat* tete = NULL; // Liste initialement vide

    // Insérer les plats dans la liste
    insererPlat(&tete, plat1);
    insererPlat(&tete, plat2);
    insererPlat(&tete, plat3);

    // Appeler la fonction à tester pour rechercher une catégorie existante et un mot-clé existant
    printf("Plats de la catégorie 'tag2' contenant le mot-clé 'Plat':\n");
    rechercherParCategorieEtMotCle(tete, "tag2", "Plat");

    // Appeler la fonction à tester pour rechercher une catégorie existante et un mot-clé inexistant
    printf("\nPlats de la catégorie 'tag3' contenant le mot-clé 'Pizza':\n");
    rechercherParCategorieEtMotCle(tete, "tag3", "Pizza");

    // Appeler la fonction à tester pour rechercher une catégorie inexistante et un mot-clé existant
    printf("\nPlats de la catégorie 'tag7' contenant le mot-clé 'Plat':\n");
    rechercherParCategorieEtMotCle(tete, "tag7", "Plat");

    // Appeler la fonction à tester pour rechercher une catégorie inexistante et un mot-clé inexistant
    printf("\nPlats de la catégorie 'tag8' contenant le mot-clé 'Pizza':\n");
    rechercherParCategorieEtMotCle(tete, "tag8", "Pizza");

    // Nettoyer la mémoire allouée pour les plats
    libererPlats(tete);
}




void test_compterNombreMots(void) {
    const char* phrase1 = "Ceci est une phrase de test.";
    const char* phrase2 = "Une autre phrase, avec plus de mots !";

    // Appel de la fonction pour compter les mots dans les phrases
    int resultat1 = compterNombreMots(phrase1);
    int resultat2 = compterNombreMots(phrase2);

    // Vérification des résultats
    CU_ASSERT_EQUAL(resultat1, 6); // La phrase 1 a 6 mots
    CU_ASSERT_EQUAL(resultat2, 7); // La phrase 2 a 7 mots
}

void test_creerNoeudMot(void) {
    const char* mot = "Test";

    // Appel de la fonction pour créer un nouveau nœud de mot
    struct NoeudMot* nouveauNoeud = creerNoeudMot(mot);

    // Vérification du nœud de mot créé
    CU_ASSERT_PTR_NOT_NULL(nouveauNoeud);
    CU_ASSERT_STRING_EQUAL(nouveauNoeud->mot, mot);
    CU_ASSERT_PTR_NULL(nouveauNoeud->suivant);

    // Libération de la mémoire allouée pour le nœud de mot
    free(nouveauNoeud);
}


void test_insererMot(void) {
    const char* mot1 = "Mot1";
    const char* mot2 = "Mot2";

    // Liste initialement vide
    struct NoeudMot* tete = NULL;

    // Insérer le premier mot dans la liste
    insererMot(&tete, mot1);

    // Vérifier si le premier mot a été inséré correctement
    CU_ASSERT_PTR_NOT_NULL(tete);
    CU_ASSERT_STRING_EQUAL(tete->mot, mot1);
    CU_ASSERT_PTR_NULL(tete->suivant);

    // Insérer le deuxième mot dans la liste
    insererMot(&tete, mot2);

    // Vérifier si le deuxième mot a été inséré correctement
    CU_ASSERT_PTR_NOT_NULL(tete->suivant);
    CU_ASSERT_STRING_EQUAL(tete->suivant->mot, mot2);
    CU_ASSERT_PTR_NULL(tete->suivant->suivant);

    // Nettoyage de la liste en libérant la mémoire allouée
    libererNoeudMot(tete);
}


void test_MotExiste(void) {
    // Créer une liste de mots de test
    struct NoeudMot* tete = NULL;
    insererMot(&tete, "mot1");
    insererMot(&tete, "mot2");
    insererMot(&tete, "mot3");

    // Vérifier si les mots existent dans la liste
    CU_ASSERT_EQUAL(MotExiste(tete, "mot1"), 1);
    CU_ASSERT_EQUAL(MotExiste(tete, "mot2"), 1);
    CU_ASSERT_EQUAL(MotExiste(tete, "mot3"), 1);
    CU_ASSERT_EQUAL(MotExiste(tete, "mot4"), 0);

    // Libérer la mémoire allouée pour les mots
    libererNoeudMot(tete);
}

void test_compterMotsFichier(void) {
    int numMotUniques = 0;
    int numTotalMots = 0;
    const char* filename = "test_file.txt"; // Nom du fichier de test

    // Créer un fichier de test avec quelques mots
    FILE* testFile = fopen(filename, "w");
    if (testFile == NULL) {
        printf("Erreur lors de la création du fichier de test.\n");
        exit(EXIT_FAILURE);
    }
    fprintf(testFile, "word1 word2 word3\n");
    fclose(testFile);

    // Appeler la fonction à tester
    compterMotsFichier(filename, &numMotUniques, &numTotalMots);

    // Vérifier les résultats
    CU_ASSERT_EQUAL(numMotUniques, 3); // Trois mots uniques dans le fichier de test
    CU_ASSERT_EQUAL(numTotalMots, 3);  // Trois mots au total dans le fichier de test

    // Nettoyer le fichier de test
    remove(filename);
}


void test_compterLignesFichier(void) {
    const char* filename = "test_file.txt"; // Nom du fichier de test

    // Créer un fichier de test avec quelques lignes
    FILE* testFile = fopen(filename, "w");
    if (testFile == NULL) {
        printf("Erreur lors de la création du fichier de test.\n");
        exit(EXIT_FAILURE);
    }
    fprintf(testFile, "Première ligne\n");
    fprintf(testFile, "Deuxième ligne\n");
    fprintf(testFile, "Troisième ligne\n");
    fclose(testFile);

    // Appeler la fonction à tester
    int resultat = compterLignesFichier(filename);

    // Vérifier le résultat
    CU_ASSERT_EQUAL(resultat, 3); // Le fichier de test a 3 lignes

    // Nettoyer le fichier de test
    remove(filename);
}


void test_compterLettres(void) {
    // Définir le nom du fichier de test
    const char* filename = "test_file.txt";

    // Créer un fichier de test avec quelques lettres
    FILE* testFile = fopen(filename, "w");
    if (testFile == NULL) {
        printf("Erreur lors de la création du fichier de test.\n");
        exit(EXIT_FAILURE);
    }
    fprintf(testFile, "Hello, world! This is a test file for counting letters.\n");
    fclose(testFile);

    // Déclarer un tableau pour compter les lettres
    int lettreCompte[26] = {0};

    // Appeler la fonction à tester
    compterLettres(filename, lettreCompte);

    // Vérifier les résultats pour quelques lettres
    CU_ASSERT_EQUAL(lettreCompte['h' - 'a'], 2); // Deux 'h'
    CU_ASSERT_EQUAL(lettreCompte['w' - 'a'], 1); // Un 'w'
    CU_ASSERT_EQUAL(lettreCompte['r' - 'a'], 3); // Trois 'r'
    CU_ASSERT_EQUAL(lettreCompte['d' - 'a'], 1); // Un 'd'
    CU_ASSERT_EQUAL(lettreCompte['i' - 'a'], 4); // Quatre 'i'
    CU_ASSERT_EQUAL(lettreCompte['f' - 'a'], 2); // Deux 'f'

    // Nettoyer le fichier de test
    remove(filename);
}

void test_trouverLettreFrequente(void) {
    // Créer un tableau de comptage des lettres
    int lettreCompte[TAILLE_ALPHABET] = {0};
    lettreCompte['e' - 'a'] = 3;
    lettreCompte['t' - 'a'] = 4;
    lettreCompte['s' - 'a'] = 5;

    // Appeler la fonction à tester
    char lettre = trouverLettreFrequente(lettreCompte);

    // Vérifier le résultat
    CU_ASSERT_EQUAL(lettre, 's'); // La lettre la plus fréquente est 's'
}


void test_compterCategories(void) {
    // Créer un fichier de test avec quelques catégories
    const char* filename = "categories_test.txt";
    FILE* testFile = fopen(filename, "w");
    if (testFile == NULL) {
        printf("Erreur lors de la création du fichier de test.\n");
        exit(EXIT_FAILURE);
    }
    fprintf(testFile, "[Catégorie1] [Catégorie2]\n");
    fclose(testFile);

    // Appeler la fonction à tester
    int result = compterCategories(filename);

    // Vérifier le résultat
    CU_ASSERT_EQUAL(result, 2); // La fonction devrait trouver 2 catégories dans le fichier de test

    // Nettoyer le fichier de test
    remove(filename);
}

void test_extraireNomRecette(void) {
    const char* recetteComplete = "[NomRecette] Description de la recette";
    char nomRecette[MAX_NOM_LONGUEUR];

    // Appeler la fonction à tester
    extraireNomRecette(recetteComplete, nomRecette);

    // Vérifier que le nom de la recette ne dépasse pas la longueur maximale attendue
    CU_ASSERT_TRUE(strlen(nomRecette) < MAX_NOM_LONGUEUR);
}






int main() {
    CU_initialize_registry();

    CU_pSuite suite = CU_add_suite("Suite_de_tests", NULL, NULL);
    CU_add_test(suite, "test_creerPlat", test_creerPlat);
    CU_add_test(suite, "test_insererPlat", test_insererPlat);
  CU_add_test(suite, "test_comparerNom", test_comparerNom);
    CU_add_test(suite, "test_trierNomPlats", test_trierNomPlats);
    CU_add_test(suite, "test_compterNombreMots", test_compterNombreMots);
    CU_add_test(suite, "test_rechercherParCategorie", test_rechercherParCategorie);
    CU_add_test(suite, "test_rechercherParCategorieEtMotCle", test_rechercherParCategorieEtMotCle);
    CU_pSuite stats = CU_add_suite("Suite_de_stats", NULL, NULL);

    CU_add_test(stats, "test_creerNoeudMot", test_creerNoeudMot);
    CU_add_test(stats, "test_insererMot", test_insererMot);
    CU_add_test(stats, "test_MotExiste", test_MotExiste);
    CU_add_test(stats, "test_compterMotsFichier", test_compterMotsFichier);
    CU_add_test(stats, "test_compterLignesFichier", test_compterLignesFichier);
    CU_add_test(stats, "test_compterLettres", test_compterLettres);
    CU_add_test(stats, "test_trouverLettreFrequente", test_trouverLettreFrequente);
    CU_add_test(stats, "test_compterCategories", test_compterCategories);
    CU_add_test(stats, "test_extraireNomRecette", test_extraireNomRecette);

    CU_basic_run_tests();
    CU_cleanup_registry();

    return 0;
}

