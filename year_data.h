#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#include <stdio.h>
#include <stdlib.h>
#include "csv.h"
#include "utils.h"
#include "crash_data.h"

#define ANNEE_DEBUT 2005
#define ANNEE_FIN   2024
#define NB_ANNEES   20 // bornes des annees (2024 - 2005 + 1 = 20 ans)


typedef struct {
    int nb_accidents;
    int indemnes;         //severity == 1 : indemne 
    int tues;           // severity == 2 : tué 
    int blesses_graves; // severity == 3 : blessé grave 
    int blesses_legers;   // severity == 4 : blessé léger 
} StatsAnnee;


void compter_victime(StatsAnnee *stats, const Ligne *ligne);
NoeudAccident *ajouter_accident(StatsAnnee *stats, const Ligne *ligne, NoeudAccident *avl);
void afficher_stats_annee(int annee, const StatsAnnee *stats);
void lancer_mode_annee(FILE *fichier);

#endif
