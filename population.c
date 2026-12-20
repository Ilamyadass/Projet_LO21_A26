#include <stdio.h>
#include <stdlib.h>
#include "population.h"

/* ajoute ind en tête de pop et renvoie la nouvelle tête (pas de copie de ind) */
Population ajouteTete(Population pop, Individu ind){
    CellulePop *C = (CellulePop *) malloc(sizeof(CellulePop));
    if (C == NULL){
        return pop;
    }
    C->individu = ind;
    C->suiv = pop;
    return C;
}

/* initialisation aléatoire d'une population de tPop individus */
Population initPopulation(int tPop){
    Population pop = NULL;
    for (int i = 0; i < tPop; i++){
        pop = ajouteTete(pop, initIndividu());
    }
    return pop;
}

/* partition pour le quicksort : ordre de qualité décroissante */
Population partition(Population debut, Population apres){
    float qPivot = qualiteIndividu(debut->individu);
    Individu tmp;
    Population p = debut;
    Population q = debut->suiv;
    while (q != apres){
        if (qualiteIndividu(q->individu) > qPivot){
            p = p->suiv;
            tmp = p->individu;
            p->individu = q->individu;
            q->individu = tmp;
        }
        q = q->suiv;
    }
    tmp = debut->individu;
    debut->individu = p->individu;
    p->individu = tmp;
    return p;
}

void quickSort(Population debut, Population apres){
    if ((debut != apres) && (debut->suiv != apres)){
        Population p = partition(debut, apres);
        quickSort(debut, p);
        quickSort(p->suiv, apres);
    }
}

void triPopulation(Population pop){
    quickSort(pop, NULL);
}

/* copie complète (profonde) d'un individu */
Individu copieIndividu(Individu individu){
    if (individu == NULL){
        return NULL;
    }
    Individu C = (Cellule *) malloc(sizeof(Cellule));
    C->bit = individu->bit;
    C->suiv = copieIndividu(individu->suiv);
    return C;
}

void libererIndividu(Individu ind){
    while (ind != NULL){
        Cellule *suivant = ind->suiv;
        free(ind);
        ind = suivant;
    }
}

void libererPopulation(Population pop){
    while (pop != NULL){
        CellulePop *suivant = pop->suiv;
        libererIndividu(pop->individu);
        free(pop);
        pop = suivant;
    }
}

int longueurPopulation(Population pop){
    int n = 0;
    while (pop != NULL){
        n++;
        pop = pop->suiv;
    }
    return n;
}

/* garde les tSelect premiers, complète le reste par recopie de ces tSelect premiers */
void selection(Population pop, int tSelect){
    Population C = pop;
    for (int i = 0; i < tSelect; i++){
        if (C != NULL) C = C->suiv;
    }
    Population S = pop;
    int k = 0;
    while (C != NULL){
        libererIndividu(C->individu);
        C->individu = copieIndividu(S->individu);
        C = C->suiv;
        S = S->suiv;
        k++;
        if (k == tSelect){
            S = pop;
            k = 0;
        }
    }
}

/* renvoie un individu au hasard parmi les n individus de pop (n > 0) */
Individu individuAleatoire(Population pop, int n){
    int r = rand() % n;
    while (r > 0){
        pop = pop->suiv;
        r--;
    }
    return pop->individu;
}

/* crée P2 à partir de P1 ; P1 n'est pas modifiée */
Population croisePop(Population P1){
    int n = longueurPopulation(P1);
    Population P2 = NULL;
    int taille = 0;
    while (taille < n){
        Individu a = copieIndividu(individuAleatoire(P1, n));
        Individu b = copieIndividu(individuAleatoire(P1, n));
        croiseIndividu(a, b, pCroise);
        P2 = ajouteTete(P2, a);
        taille++;
        if (taille < n){
            P2 = ajouteTete(P2, b);
            taille++;
        } else {
            libererIndividu(b);
        }
    }
    return P2;
}