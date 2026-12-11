#include "year_data.h"

void compter_victime(StatsAnnee *stats, const Ligne *ligne) { // incremente le bon compteur de gravite pr la victime (const = lecture seule
    switch (ligne->gravite) {
        case 1:
            stats->indemnes++;
            break;
        case 2:
            stats->tues++;
            break;
        case 3:
            stats->blesses_graves++;
            break;
        case 4:
            stats->blesses_legers++;
            break;
        default:
            break;
    }
}

NoeudAccident *ajouter_accident(StatsAnnee *stats, const Ligne *ligne, NoeudAccident *avl) { // compte un accident une seule fois, meme si le fichier n est pas trie : l AVL garde tous les accidents deja vus
    int h;
    if (rechercher_accident(avl, ligne->annee, ligne->id_collision) == NULL) { // accident jamais vu
        avl = inserer_accident(avl, ligne, &h); // on le retient
        stats->nb_accidents++; // et on le compte
    }
    return avl;
}

void afficher_stats_annee(int annee, const StatsAnnee *stats) { // affiche le bilan d une annee choisie par l utilisateur
    int total_victimes = stats->indemnes + stats->tues + stats->blesses_graves + stats->blesses_legers;

    printf("\n=== Statistiques pour l'annee %d ===\n", annee);
    printf("Nombre total d'accidents : %d\n", stats->nb_accidents);
    printf("Nombre total de victimes  : %d\n", total_victimes);
    printf("  - Indemnes       : %d\n", stats->indemnes);
    printf("  - Tues           : %d\n", stats->tues);
    printf("  - Blesses graves : %d\n", stats->blesses_graves);
    printf("  - Blesses legers : %d\n", stats->blesses_legers);
    printf("=====================================\n");
}

void lancer_mode_annee(FILE *fichier) { // fonction principale du mode YEAR_DATA
    Ligne ligne;
    NoeudAccident *avl = NULL; // AVL des accidents deja comptes

    StatsAnnee annees[NB_ANNEES]; // tab statique de 20 cases (years[0] = 2005 jusqua years[19] = 2024)
    for (int i = 0; i < NB_ANNEES; i++) {
        // init a 0 de tous les compteurs au depart
        annees[i].nb_accidents = 0;
        annees[i].tues = 0;
        annees[i].indemnes = 0;
        annees[i].blesses_graves = 0;
        annees[i].blesses_legers = 0;
    }

    // lecture du csv ligne par ligne et remplissage du tab
    while (lire_ligne(fichier, &ligne) == 1) {
        if (ligne.annee >= ANNEE_DEBUT && ligne.annee <= ANNEE_FIN) {
            // ligne.annee - ANNEE_DEBUT donne un indice entre 0 et 19
            compter_victime(&annees[ligne.annee - ANNEE_DEBUT], &ligne);
            avl = ajouter_accident(&annees[ligne.annee - ANNEE_DEBUT], &ligne, avl);
        }
    }
    liberer_avl(avl); // l AVL ne sert plus apres la lecture

    // menu interactif en boucle jusqu a ce que l utilisateur tape 0
    int annee_choisie = -1;

    while (annee_choisie != 0) {
        printf("\nEntrez une annee entre %d et %d (ou 0 pour quitter) : ", ANNEE_DEBUT, ANNEE_FIN);

        annee_choisie = lire_entier(0, ANNEE_FIN);

        if (annee_choisie == 0) {
            printf("Fin du mode YEAR_DATA.\n");
        }
        else if (annee_choisie < ANNEE_DEBUT) { // si l utilisateur tape entre 1 et 2004

            printf("Annee invalide. Veuillez choisir entre %d et %d.\n", ANNEE_DEBUT, ANNEE_FIN);
        }
        else {
            afficher_stats_annee(annee_choisie, &annees[annee_choisie - ANNEE_DEBUT]);
        }
    }
}

  
