#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "individu.h"
#include "population.h"

int main(void){
    srand(time(NULL));

    int taillePop = TAILLE_POP_MIN + rand() % (TAILLE_POP_MAX - TAILLE_POP_MIN + 1);
    int tauxSelect = TAUX_SELECT_MIN + rand() % (TAUX_SELECT_MAX-TAUX_SELECT_MIN+1);       /* 10 % à 90 % */
    int nbGen      = NGEN_MIN + rand() % (NGEN_MAX-NGEN_MIN+1);      /* 20 à 200 */
    int tSelect    = taillePop * tauxSelect / 100;

    if (tSelect < 1) tSelect = 1;
    printf("taillePopulation = %d, tSelect = %d (%d%%), nGen = %d\n", taillePop, tSelect, tauxSelect, nbGen);
    Population pop = initPopulation(taillePop);

    for (int i = 0; i < nbGen; i++){
        Population nouvelle = croisePop(pop);
        libererPopulation(pop);
        pop = nouvelle;
        triPopulation(pop);
        selection(pop, tSelect);
    }

    /* afficher le meilleur individu : la tête de la liste (déjà triée) */
    Individu meilleur = pop->individu;
    printf("Meilleur individu : ");
    for (Cellule *c = meilleur; c != NULL; c = c->suiv){
        printf("%d", c->bit);
    }
    printf("\nValeur = %d, qualité = %f\n", decodeIndiv(meilleur), qualiteIndividu(meilleur));

    libererPopulation(pop);
    return 0;
}