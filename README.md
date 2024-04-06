## INF3135 - Construction et maintenance de logiciels  -TP3 - Hiver 2024

```sh
Projet : Recherche 
```
## Description du programme.

Dans le cadre du TP3, nous devons concevoir un logiciel servant à effectuer des recherhes dans une banque de recettes.
L'utilisateur aura la possibilité de spécifier un fichier au démarrage. Le fichier contiendra la banque de recettes dans laquelle
nous effectuerons des recherches. Chaque ligne du fichier contiendra une recette avec les catégories dans lesquelles elle doit 
apparaitre. Une recette est obligatoirement dans une catégorie mais pourrait aussi apparaitre dans plusieurs catégories. Les catégories 
apparaissent entre crochets, après le nom de la recette.
Au démarrae de l'application, l'application doit etre chargée en mémoire dans une structure de données.
Ensuite, l'application doit saisir au clavier des instructions de recherche et afficher les résultats.
Comment vont se passer les recherches? 
Alors il y'a deux types de recherches : la recherche par catégorie et la recherche par catégorie et mot clé.
En quoi consiste ces deux types de recherches ? 
- La recherche par catégorie : Cette recherche ne prendra que le nom de la catégorie et affichera toutes les recettes dans cette catégorie.
Si la c&tégorie n'existe pas : le message 'Catégorie inexistante.' doit etre affiché.
- La recherche par catégorie et mot-clé : Elle prendra le nom de la catégorie et un mot clé, séparés par un
ou plusieurs espaces. Le mot clé est un mot qui doit etre present dans le nom de la recette. Si la catégorie
de la recette n'existe pas le message 'Catégorie inexistante' doit etre affiché, si aucune recette ne correspond aux critères , le message
'Aucune recette trouvée' doit etre affiché. 
Tout autre combinaision est considérée invalide et donc nous aurons le message 'Recherche invalide'.
Notons que les résulats des recherches sont triés par ordre alphabétique et les critères de recherches sont insensibles à la casse.
NB: Nous avons la possibilité  de quitter le programme lorsque nous le voulons : il suffit juste d'entrer la lettre 'q ou Q'.

## Fonctionnement du programme.

Le projet est structuré comme suit :
4 modules (list.c, stats.c, recherche.c et main.c).
Le module list.c s'occupe de la partie liste chainée. Tout ce qui est en rapport avec recettes, création , insertion, les types de recherches etc...sont 
implémentés dans cette partie.
Le deuxième module stats.c s'occupe de la partie statistiques du logiciel que nous allons parler un peu plus pas.
Le troisième module recherche.c est en quelque sorte le point de départ du logiciel, tout ce qui est en rapport avec le traitement des arguments en ligne de 
commande, le calcul et l'écriture dans le fichier statistiques. En gros il s'agit des méthodes essentielles à appeler dans le main.
Le dernier module main.c est le point d'entrée du logiciel. C'est à l'intérieur que le logiciel s'éxecute.

Notons que chaque fichier est lié respectivement à leur entete : list.c lié à list.h, stats.c à stats.h, recherche.c à recherche.h.
Les fichiers .h contiennent les déclarations des fonctions qui sont implémentées respectivement dans les fichiers .c.

## Gestion statistiques.
Voici les statistiques à produire 
- Le nombre de lignes dans le fichier d'entrée.
- Le nombre de mots sans doublons.
- Le nommbre de mots avec doublons.
- La lettre la plsu fréquente (sans considérer les doublons).
- Le nombre de catégories.
- Le nombre de recettes.
- La catégorie qui a le plus grand nombre de recettes.
- La recette la plus longue (en termes de nombre de caractères).

## Compilation et éxecution du programme.
J'ai créer un fichier Makefile qui permet de compiler le projet. Dans le meme repertoire ou se trouve les fichiers list.h, list.c, stats.h, stats.c, recherche.h, recherche.c et main.c , 
j'execute la commande 'make', cette commande compile les 4 fichiers .h successivement et crée un éxecutable nommé recherche.
Il faut s'assurer que tous les fichiers soient dans le meme repertoire.
Pour lancer le logiciel il faut entrer à la ligne de commande :
```sh
./recherche liste.txt
```
liste.txt étant le fichier le fichier contenant la banque de données. Ce fichier doit bel et bien exister.

Une autre facon d'éxecuter :
```sh
./recherche liste.txt -S stats.txt
```
Une fois cette commande executée, le logiciel est lancé mais cette fois ci les statistiques citées en haut.

Pour les deux types d'execution , nous aurons la possibilité d'effectuer nos recherches. Le programme va tourner en boucle jusqu'à ce que
l'utilisateur lui meme décide de quitter le jeu et là il aura un message 'Au revoir'.

## Gestion des tests.
Cunits : Avant de tout commencer , j'ai entré la commande :
```sh
sudo apt install libcunit libcunit1-doc libcunit1-dev
```
Cette commande procède aux installations.

Ensuite, j'ai créé le fichier cunit.c dans lequel j'écris tous les scénarios possibles de tests pour couvrir 70% de code.

Pour compiler il faut entrer la commande :
```sh
gcc cunit.c -o cunit -libcunit
```
Et pour l'éxecuter en s'assurant de voir la couverture : il faut entrer la commande :

```sh
gcov ./cunit
```

Dans le cadre de mon travail, j'ai couvert 70%.


