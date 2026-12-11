#include "year_data.h"

void add_victim(YearStats *stats, const Row *row) { // incremente le bon compteur de gravite pr la victime (const = lecture seule
    switch (row->severity) {
        case 1:
            stats->unharmed++;
            break;
        case 2:
            stats->killed++;
            break;
        case 3:
            stats->serious_injuries++;
            break;
        case 4:
            stats->light_injuries++;
            break;
        default:
            break;
    }
}

void add_accident(YearStats *stats, const Row *row, int *last_year, int *last_collision_id) { // ajoute +1 accident seulement si on change d annee ou de collision_id (pcq 1 ligne = 1 victime)
    if (row->year != *last_year || row->collision_id != *last_collision_id) {
        stats->total_accidents++;
        *last_year = row->year;
        *last_collision_id = row->collision_id;
    }
}

void display_year_stats(int year, const YearStats *stats) { // affiche le bilan d une annee choisie par l utilisateur
    int total_victims = stats->unharmed + stats->killed + stats->serious_injuries + stats->light_injuries;

    printf("\n=== Statistiques pour l'annee %d ===\n", year);
    printf("Nombre total d'accidents : %d\n", stats->total_accidents);
    printf("Nombre total de victimes  : %d\n", total_victims);
    printf("  - Indemnes       : %d\n", stats->unharmed);
    printf("  - Tues           : %d\n", stats->killed);
    printf("  - Blesses graves : %d\n", stats->serious_injuries);
    printf("  - Blesses legers : %d\n", stats->light_injuries);
    printf("=====================================\n");
}

void run_year_data(FILE *file) { // fonction principale du mode YEAR_DATA
    Row row;
    int last_year = -1; // memoire de l'accident precedent
    int last_collision_id = -1;

    YearStats years[NB_YEARS]; // tab statique de 20 cases (years[0] = 2005 jusqua years[19] = 2024)
    for (int i = 0; i < NB_YEARS; i++) {
        // init a 0 de tous les compteurs au depart
        years[i].total_accidents = 0;
        years[i].killed = 0;
        years[i].unharmed = 0;
        years[i].serious_injuries = 0;
        years[i].light_injuries = 0;
    }

    // lecture du csv ligne par ligne et remplissage du tab
    while (read_row(file, &row) == 1) {
        if (row.year >= START_YEAR && row.year <= END_YEAR) {
            // row.year - START_YEAR donne un indice entre 0 et 19
            add_victim(&years[row.year - START_YEAR], &row);
            add_accident(&years[row.year - START_YEAR], &row, &last_year, &last_collision_id);
        }
    }

    // menu interactif en boucle jusqu a ce que l utilisateur tape 0
    int chosen_year = -1;

    while (chosen_year != 0) {
        printf("\nEntrez une annee entre %d et %d (ou 0 pour quitter) : ", START_YEAR, END_YEAR);

        chosen_year = readInt(0, END_YEAR);

        if (chosen_year == 0) {
            printf("Fin du mode YEAR_DATA.\n");
        }
        else if (chosen_year < START_YEAR) { // si l utilisateur tape entre 1 et 2004

            printf("Annee invalide. Veuillez choisir entre %d et %d.\n", START_YEAR, END_YEAR);
        }
        else {
            display_year_stats(chosen_year, &years[chosen_year - START_YEAR]);
        }
    }
}

  
