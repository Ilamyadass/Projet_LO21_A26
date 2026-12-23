#ifndef population_h
#define population_h
#include "individu.h"

#define TAILLE_POP_MIN  20
#define TAILLE_POP_MAX  200
#define TAUX_SELECT_MIN 10
#define TAUX_SELECT_MAX 90
#define NGEN_MIN        20
#define NGEN_MAX        200

typedef struct CellulePop {
    Individu individu;
    struct CellulePop *suiv;
} CellulePop;
typedef CellulePop *Population;

Population ajouteTete(Population pop, Individu ind);
Population initPopulation(int tPop);
Population partition(Population debut, Population apres);
void quickSort(Population debut, Population apres);
void triPopulation(Population pop);
Individu copieIndividu(Individu individu);
void selection(Population pop, int tSelect);
Individu individuAleatoire(Population pop, int n);
Population croisePop(Population P1);
int longueurPopulation(Population pop);
void libererIndividu(Individu ind);
void libererPopulation(Population pop);

#endif