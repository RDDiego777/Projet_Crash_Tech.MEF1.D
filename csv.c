#include <stdio.h>
#include "csv.h"


int lire_ligne(FILE *fichier, Ligne *ligne){ // lit une ligne valide du csv et remplit la struct Ligne (renvoie 1 si ok, 0 si fin fichier)
    int c, i;
    int nb_lus;

    while (1) {    // boucle infinie pr sauter les lignes buguees si jamais y en a                                       
        nb_lus = fscanf(fichier, "%d;%d;", &ligne->annee, &ligne->id_collision); // lecture des 2 premiers entiers (annee et id accident)
        if (nb_lus == EOF) {                                
            return 0;   
        }

        if (nb_lus == 2) { // si les 2 premiers sont bien lus on lit la suite
            i = 0;
            c = fgetc(fichier);
            while (c != ';' && c != EOF && i < 15) { // lecture char par char du id_vehicule jusqu au ';' (max 15 char)
                ligne->id_vehicule[i] = c;
                i++;
                c = fgetc(fichier);
            }
            ligne->id_vehicule[i] = '\0';

            nb_lus = fscanf(fichier, "%d;%d;%d;%d;%d;%d", &ligne->place, &ligne->type_usager, &ligne->gravite, &ligne->genre, &ligne->annee_naissance, &ligne->trajet); // lecture des 6 dernieres colonnes de la ligne
            if (nb_lus == 6) {
                return 1;   // ligne complete bien lue
            }
        }

        // si la ligne etait incomplete on vide jusqu au retour a la ligne suivante
        c = fgetc(fichier);
        while (c != '\n' && c != EOF) {
            c = fgetc(fichier);
        }
    }
}
