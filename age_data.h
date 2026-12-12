#ifndef AGE_DATA_H
#define AGE_DATA_H
#include "csv.h"
#include "utils.h"

typedef struct NoeudAge {
    int age;
    int tab[4][3]; // ligne i = type_usager (0,1,2,3) et colonne j = genre (0,1,2)
    struct NoeudAge *suivant;
} NoeudAge;

void lancer_mode_age(FILE *fichier);
NoeudAge *creer_age(int age);
NoeudAge *inserer_age(NoeudAge *tete, const Ligne *ligne);
int compter_age(const NoeudAge *noeud, int filtre_type, int filtre_genre);
void pyramide(NoeudAge *tete, int mode, int filtre_type, int filtre_genre, int tranche);

#endif
