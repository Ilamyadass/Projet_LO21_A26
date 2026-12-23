#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "individu.h"


Individu initIndividu(void){
    Individu ind = NULL;
    Cellule *c;
    int i;

    for (i = 0; i < longIndiv; i++) {
        c = (Cellule *) malloc(sizeof(Cellule));// allocation de la memoire de façon dynamique//
        c->bit = rand() % 2;
        c->suiv = ind;
        ind = c;
    }
    return ind;
} 

Individu initIndividuRecurs(int longIndividu){
    if (longIndividu == 0){
        return NULL;
    }
    Cellule *C = (Cellule *) malloc(sizeof(Cellule));
    if (C == NULL){
        return NULL;
    }
    C->bit = rand() % 2;
    C->suiv = initIndividuRecurs(longIndividu - 1);
    return C;
}

int decodeIndiv(Individu indiv){
    int valeur = 0;
    Cellule *C = indiv;
    while (C != NULL){
        valeur = valeur*2 + C->bit;
        C = C->suiv;
    }
    return valeur;
}

void croiseIndividu(Individu i1, Individu i2, float probCroise){
    Cellule *C1 = i1;
    Cellule *C2 = i2;
    while ((C1 != NULL) && (C2 != NULL)){
        double proba = (double)rand()/RAND_MAX;
        if (proba < probCroise){
            Bit tmp = C1->bit;
            C1->bit = C2->bit;
            C2->bit = tmp;
        }
        C1 = C1->suiv;
        C2 = C2->suiv;
    }
}

float qualiteIndividu(Individu Ind){
    int valeur = decodeIndiv(Ind);
    double x = (valeur/pow(2,longIndiv))*(B-A)+A;
#ifdef F2
    return -log(x);
#else
    return -(x * x);
#endif
}
