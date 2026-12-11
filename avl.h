#ifndef AVL_H
#define AVL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csv.h"

// 3e etage : liste chainee des victimes d un vehicule
typedef struct NoeudVictime {
    int age;
    int type_usager;
    int genre;
    int gravite;
    struct NoeudVictime *suivant;
} NoeudVictime;

// 2e etage : liste chainee des vehicules impliques dans un accident
typedef struct NoeudVehicule {
    char id_vehicule[16];
    int trajet;
    NoeudVictime *victimes;
    struct NoeudVehicule *suivant;
} NoeudVehicule;

// 1er etage : noeud de l avl = 1 accident unique
typedef struct NoeudAccident {
    int annee;
    int id_collision;
    int equilibre;
    NoeudVehicule *vehicules;
    struct NoeudAccident *gauche;
    struct NoeudAccident *droite;
} NoeudAccident;

int max2(int a, int b);
int min2(int a, int b);
int max3(int a, int b, int c);
int min3(int a, int b, int c);

NoeudAccident *rotation_gauche(NoeudAccident *a);
NoeudAccident *rotation_droite(NoeudAccident *a);
NoeudAccident *double_rotation_gauche(NoeudAccident *a);
NoeudAccident *double_rotation_droite(NoeudAccident *a);
NoeudAccident *equilibrer_avl(NoeudAccident *a);
void liberer_avl(NoeudAccident *racine);

#endif
