#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include "individu.h"
#include "population.h"

/* "alea" permet de laisser le programme tirer un paramètre au hasard. */
int lireParametre(const char *texte, int min, int max, int *valeur){
    char *fin;
    long nombre;
    if (strcmp(texte, "alea") == 0){
        *valeur = min + rand() % (max - min + 1);
        return 1;
    }
    errno = 0;
    nombre = strtol(texte, &fin, 10);
    if (errno != 0 || fin == texte || *fin != '\0' || nombre < min || nombre > max){
        return 0;
    }
    *valeur = (int)nombre;
    return 1;
}

int main(int argc, char *argv[]){
    int taillePop, tauxSelect, nbGen, tSelect;
    srand((unsigned int)time(NULL));

    if (argc != 1 && argc != 4){
        fprintf(stderr, "Utilisation : %s [taille taux nombre_generations]\n", argv[0]);
        fprintf(stderr, "Pour un tirage aleatoire, utiliser alea ou omettre les trois valeurs.\n");
        return EXIT_FAILURE;
    }
    if (!lireParametre(argc == 1 ? "alea" : argv[1], TAILLE_POP_MIN, TAILLE_POP_MAX, &taillePop) ||
        !lireParametre(argc == 1 ? "alea" : argv[2], TAUX_SELECT_MIN, TAUX_SELECT_MAX, &tauxSelect) ||
        !lireParametre(argc == 1 ? "alea" : argv[3], NGEN_MIN, NGEN_MAX, &nbGen)){
        fprintf(stderr, "Valeurs attendues : taille 20-200, taux 10-90, generations 20-200, ou alea.\n");
        return EXIT_FAILURE;
    }
    tSelect = taillePop * tauxSelect / 100;
    if (tSelect < 1) tSelect = 1;
#ifdef F2
    printf("Fonction : f2\n");
#else
    printf("Fonction : f1\n");
#endif
    printf("taillePopulation = %d, tSelect = %d (%d%%), nGen = %d\n", taillePop, tSelect, tauxSelect, nbGen);
    Population pop = initPopulation(taillePop);

    for (int i = 0; i < nbGen; i++){
        Population nouvelle = croisePop(pop);
        libererPopulation(pop);
        pop = nouvelle;
        triPopulation(pop);
        selection(pop, tSelect);
    }

    Individu meilleur = pop->individu;
    printf("Meilleur individu : ");
    for (Cellule *c = meilleur; c != NULL; c = c->suiv){
        printf("%d", c->bit);
    }
    printf("\nValeur = %d, qualite = %f\n", decodeIndiv(meilleur), qualiteIndividu(meilleur));
    libererPopulation(pop);
    return EXIT_SUCCESS;
}
