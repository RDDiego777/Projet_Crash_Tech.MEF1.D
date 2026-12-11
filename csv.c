#include <stdio.h>
#include "csv.h"


int read_row(FILE *file, Row *row){ // lit une ligne valide du csv et remplit la struct row (renvoie 1 si ok, 0 si fin fichier)
    int c, i;
    int nb_read;

    while (1) {    // boucle infinie pr sauter les lignes buguees si jamais y en a                                       
        nb_read = fscanf(file, "%d;%d;", &row->year, &row->collision_id); // lecture des 2 premiers entiers (annee et id accident)
        if (nb_read == EOF) {                                
            return 0;   
        }

        if (nb_read == 2) { // si les 2 premiers sont bien lus on lit la suite
            i = 0;
            c = fgetc(file);
            while (c != ';' && c != EOF && i < 15) { // lecture char par char du vehicle_id jusqu au ';' (max 15 char)
                row->vehicle_id[i] = c;
                i++;
                c = fgetc(file);
            }
            row->vehicle_id[i] = '\0';

            nb_read = fscanf(file, "%d;%d;%d;%d;%d;%d", &row->location, &row->user_type, &row->severity, &row->gender, &row->birth_year, &row->purpose); // lecture des 6 dernieres colonnes de la ligne
            if (nb_read == 6) {
                return 1;   // ligne complete bien lue
            }
        }

        // si la ligne etait incomplete on vide jusqu au retour a la ligne suivante
        c = fgetc(file);
        while (c != '\n' && c != EOF) {
            c = fgetc(file);
        }
    }
}
