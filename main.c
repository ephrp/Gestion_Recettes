#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "list.h"
#include "stats.h"
#include "recherche.h"


int main(int argc, char *argv[]){
	const char* fichierEntree = NULL;
	const char* fichierStatistiques = NULL;
	traiterArgumentsLigneCommande(argc, argv, &fichierEntree, &fichierStatistiques);
	if (fichierEntree && fichierStatistiques) {
		calculerEtEcrireStatistiques(fichierEntree, fichierStatistiques);
	}
	if (fichierEntree) {
		chargerDonneesEtRechercher(fichierEntree);
	}
	return 0;
}





