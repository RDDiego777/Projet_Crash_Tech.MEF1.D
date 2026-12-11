#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csv.h"
#include "utils.h"
#include "avl.h"

NoeudVictime *creer_victime(const Ligne *ligne);
void ajouter_victime(NoeudVehicule *ve, const Ligne *ligne);
NoeudVehicule *ajouter_vehicule_et_victime(NoeudVehicule *tete, const Ligne *ligne);
int comparer_accidents(int annee1, int id1, int annee2, int id2);
NoeudAccident *creer_accident(const Ligne *ligne);
NoeudAccident *rechercher_accident(NoeudAccident *accident, int annee, int id_collision);
NoeudAccident *inserer_accident(NoeudAccident *a, const Ligne *ligne, int *h);
void afficher_motif(int motif);
void afficher_accident(const NoeudAccident *accident);
void lancer_mode_accident(FILE *fichier);

#endif
