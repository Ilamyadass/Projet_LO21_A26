#ifndef individu_h
#define individu_h

/*definition des variables*/
#ifdef F2
#define A (0.1)
#define B (5.0)
#define longIndiv 16
#else
#define A (-1.0)
#define B (1.0)
#define longIndiv 8
#endif
#define pCroise (0.5)


typedef unsigned char Bit;

/* definition de la suite de bits en tant que liste chainée*/
typedef struct Cellule {
    Bit bit;
    struct Cellule *suiv;
} Cellule;

typedef Cellule *Individu;   /* liste chainee de bits */


/* en-tetes des fonctions */
Individu initIndividu(void);
Individu initIndividuRecurs(int longIndividu);
int decodeIndiv(Individu indiv);
void croiseIndividu(Individu i1, Individu i2, float probCroise);
float qualiteIndividu(Individu Ind);

#endif