#include "crash_data.h"

NoeudVictime *creer_victime(const Ligne *ligne) {
    NoeudVictime *v = malloc(sizeof(NoeudVictime));
    if (v == NULL) {
        printf("Erreur d'allocation memoire !\n");
        exit(1);
    }
    if (ligne->annee_naissance > 0 && ligne->annee >= ligne->annee_naissance) {
        v->age = ligne->annee - ligne->annee_naissance;
    } else {
        v->age = -1;
    }
    v->type_usager = ligne->type_usager;
    v->genre = ligne->genre;
    v->gravite = ligne->gravite;
    v->suivant = NULL;
    return v;
}

void ajouter_victime(NoeudVehicule *ve, const Ligne *ligne) {
    if (ve == NULL) {
        return;
    }
    NoeudVictime *nouveau = creer_victime(ligne);
    nouveau->suivant = ve->victimes;
    ve->victimes = nouveau;
}

NoeudVehicule *ajouter_vehicule_et_victime(NoeudVehicule *tete, const Ligne *ligne) {
    NoeudVehicule *courant = tete;
    while (courant != NULL) {
        if (strcmp(courant->id_vehicule, ligne->id_vehicule) == 0) {
            ajouter_victime(courant, ligne);
            return tete;
        }
        courant = courant->suivant;
    }

    NoeudVehicule *nouveau = malloc(sizeof(NoeudVehicule));
    if (nouveau == NULL) {
        printf("Erreur d'allocation memoire pour un vehicule.\n");
        exit(1);
    }
    strcpy(nouveau->id_vehicule, ligne->id_vehicule);
    nouveau->trajet = ligne->trajet;
    nouveau->victimes = NULL;
    ajouter_victime(nouveau, ligne);
    nouveau->suivant = NULL;

    if (tete == NULL) {
        return nouveau;
    }
    courant = tete;
    while (courant->suivant != NULL) {
        courant = courant->suivant;
    }
    courant->suivant = nouveau;
    return tete;
}

int comparer_accidents(int annee1, int id1, int annee2, int id2) {
    if (annee1 < annee2 || (annee1 == annee2 && id1 < id2)) {
        return -1;
    }
    else if (annee1 > annee2 || (annee1 == annee2 && id1 > id2)) {
        return 1;
    }
    else {
        return 0;
    }
}

NoeudAccident *creer_accident(const Ligne *ligne) {
    NoeudAccident *accident = malloc(sizeof(NoeudAccident));
    if (accident == NULL) {
        printf("Erreur d'allocation memoire !\n");
        exit(1);
    }
    accident->annee = ligne->annee;
    accident->id_collision = ligne->id_collision;
    accident->equilibre = 0;
    accident->vehicules = NULL;
    accident->gauche = NULL;
    accident->droite = NULL;
    return accident;
}

NoeudAccident *rechercher_accident(NoeudAccident *accident, int annee, int id_collision) {
    if (accident == NULL) {
        return NULL;
    }
    if (comparer_accidents(annee, id_collision, accident->annee, accident->id_collision) == -1) {
        return rechercher_accident(accident->gauche, annee, id_collision);
    }
    else if (comparer_accidents(annee, id_collision, accident->annee, accident->id_collision) == 1) {
        return rechercher_accident(accident->droite, annee, id_collision);
    }
    else {
        return accident;
    }
}

NoeudAccident *inserer_accident(NoeudAccident *a, const Ligne *ligne, int *h) {
    if (a == NULL) {
        *h = 1;
        return creer_accident(ligne);
    }
    else if (comparer_accidents(ligne->annee, ligne->id_collision, a->annee, a->id_collision) < 0) {
        a->gauche = inserer_accident(a->gauche, ligne, h);
        *h = -*h;
    }
    else if (comparer_accidents(ligne->annee, ligne->id_collision, a->annee, a->id_collision) > 0) {
        a->droite = inserer_accident(a->droite, ligne, h);
    }
    else {
        *h = 0;
        return a;
    }

    if (*h != 0) {
        a->equilibre = a->equilibre + *h;
        a = equilibrer_avl(a);
        if (a->equilibre == 0) {
            *h = 0;
        } else {
            *h = 1;
        }
    }
    return a;
}

void afficher_motif(int motif)
{
    switch (motif) {
        case 1:
            printf("Domicile - travail");
            break;
        case 2:
            printf("Domicile - ecole");
            break;
        case 3:
            printf("Courses");
            break;
        case 4:
            printf("Deplacement professionnel");
            break;
        case 5:
            printf("Loisirs");
            break;
        case -1:
        case 0:
            printf("Non renseigne");
            break;
        default:
            printf("Autre");
            break;
    }
}

void afficher_accident(const NoeudAccident *accident) {
    printf("\n=== Accident %d - n°%d ===\n", accident->annee, accident->id_collision);

    NoeudVehicule *veh = accident->vehicules;
    while (veh != NULL) {
        printf("  Vehicule %s (Motif trajet : ) :\n", veh->id_vehicule, veh->trajet);
        afficher_motif(veh->purpose);
        printf(") :\n");

        NoeudVictime *vic = veh->victimes;
        while (vic != NULL) {
            printf("    - ");

            switch (vic->type_usager) {
                case 1: printf("Conducteur | "); break;
                case 2: printf("Passager | "); break;
                case 3: printf("Pieton | "); break;
                default: printf("Usager inconnu | "); break;
            }

            switch (vic->genre) {
                case 1: printf("Homme | "); break;
                case 2: printf("Femme | "); break;
                default: printf("Genre inconnu | "); break;
            }

            if (vic->age >= 0) {
                printf("%d ans | ", vic->age);
            } else {
                printf("Age inconnu | ");
            }

            switch (vic->gravite) {
                case 1: printf("Indemne\n"); break;
                case 2: printf("Tue\n"); break;
                case 3: printf("Blesse grave\n"); break;
                case 4: printf("Blesse leger\n"); break;
                default: printf("Gravite inconnue\n"); break;
            }

            vic = vic->suivant;
        }
        veh = veh->suivant;
    }
    printf("===========================\n");
}

void lancer_mode_accident(FILE *fichier) {
    NoeudAccident *avl = NULL;
    int h = 0;
    Ligne ligne;
    NoeudAccident *accident;

    while (lire_ligne(fichier, &ligne) == 1) {         // creation de l'arbre
        accident = rechercher_accident(avl, ligne.annee, ligne.id_collision);
        if (accident == NULL) {
            h = 0;
            avl = inserer_accident(avl, &ligne, &h);
            accident = rechercher_accident(avl, ligne.annee, ligne.id_collision);
        }
        accident->vehicules = ajouter_vehicule_et_victime(accident->vehicules, &ligne);
    }

    int annee = -1;
    while (annee != 0) {
        printf("\nEntrez l'annee de l'accident (2005-2024, ou 0 pour quitter) : ");
        annee = lire_entier(0, 2024);

        if (annee == 0) {
            printf("Fin du mode CRASH_DATA.\n");
        }
        else if (annee < 2005) {
            printf("Annee invalide. Veuillez choisir entre 2005 et 2024.\n");
        }
        else {
            printf("Entrez le numero de l'accident (collision_id) : ");
            int id_collision = lire_entier(1, 99999999);

            NoeudAccident *trouve = rechercher_accident(avl, annee, id_collision);
            if (trouve == NULL) {
                printf("Accident %d - n°%d introuvable.\n", annee, id_collision);
            } else {
                afficher_accident(trouve);
            }
        }
    }

    liberer_avl(avl);
}
