#ifndef CSV_H
#define CSV_H

#include <stdio.h>  
#include<stdlib.h>

typedef struct {
    int annee;
    int id_collision;
    char id_vehicule[16];
    int place;
    int type_usager;// 1 conducteur, 2 passager, 3 pieton
    int gravite; // 1 indemne, 2 tue, 3 blesse grave, 4 blesse leger
    int genre; // 1 homme, 2 femme
    int annee_naissance;
    int trajet;
} Ligne;


int lire_ligne(FILE *fichier, Ligne *ligne);

#endif
