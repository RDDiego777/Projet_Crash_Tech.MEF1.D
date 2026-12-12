#include "age_data.h"
#define BLEU   "\033[34m"
#define ROSE   "\033[95m"
#define NORMAL "\033[0m"
#define VERT   "\033[32m"
#define JAUNE  "\033[33m"
#define ROUGE  "\033[31m"

NoeudAge *creer_age(int age) { // cree un nv maillon pr un age
    NoeudAge *nouveau = malloc(sizeof(NoeudAge));
    if (nouveau == NULL) {
        printf("Erreur d'allocation de memoire.\n");
        exit(1);
    }

    nouveau->age = age;
    nouveau->suivant = NULL;
    // init du tab 4x3 a 0
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            nouveau->tab[i][j] = 0;
        }
    }
    return nouveau;
}

NoeudAge *inserer_age(NoeudAge *tete, const Ligne *ligne) {
    if (ligne->annee_naissance <= 0) {
        return tete;
    }

    int age = ligne->annee - ligne->annee_naissance; // calcul de l age au moment de l accident (on filtre les ages improbables)
    if (age < 0 || age > 123) {
        return tete;
    }

    int ut = 0;
    if (ligne->type_usager >= 1 && ligne->type_usager <= 3) {
        ut = ligne->type_usager;
    }

    int g = 0;
    if (ligne->genre == 1 || ligne->genre == 2) {
        g = ligne->genre;
    }

    if (tete == NULL || age < tete->age) { // cas 1 : liste vide ou age plus petit que le 1er maillon -> insertion en tete
        NoeudAge *nouveau = creer_age(age);
        nouveau->tab[ut][g]++;
        nouveau->suivant = tete;
        return nouveau;
    }

    if (tete->age == age) { // cas 2 : c deja le 1er maillon -> on incremente juste la bonne case
        tete->tab[ut][g]++;
        return tete;
    }

    NoeudAge *courant = tete; // cas 3 : on avance dans la liste tant que l age suivant est plus petit
    while (courant->suivant != NULL && courant->suivant->age < age) {
        courant = courant->suivant;
    }

    if (courant->suivant != NULL && courant->suivant->age == age) {
        courant->suivant->tab[ut][g]++;
    } else {
        NoeudAge *nouvel_age = creer_age(age);
        nouvel_age->tab[ut][g]++;
        nouvel_age->suivant = courant->suivant;
        courant->suivant = nouvel_age;
    }

    return tete;
}

int compter_age(const NoeudAge *noeud, int filtre_type, int filtre_genre) { // additionne les compteurs d un maillon selon les filtres choisis (0 = tout prendre)
    int somme = 0;
    for (int ut = 0; ut < 4; ut++) {
        for (int g = 0; g < 3; g++) {
            if (filtre_type == 0 || filtre_type == ut) { // 0 = pas de filtre
                if (filtre_genre == 0 || filtre_genre == g) {
                    somme += noeud->tab[ut][g];
                }
            }
        }
    }
    return somme;
}

void afficher_barre(int longueur, char couleur[]) {
    printf("%s", couleur);
    for (int k = 0; k < longueur; k++) {
        printf("█");
    }
    printf(NORMAL);
}

void pyramide(NoeudAge *tete, int mode, int filtre_type, int filtre_genre, int tranche) {
    // 1er parcours pr calculer le nb total de victimes correspondant au filtre
    int somme = 0;
    NoeudAge *courant = tete;
    while (courant != NULL) {
        somme = somme + compter_age(courant, filtre_type, filtre_genre);
        courant = courant->suivant;
    }
    if (somme == 0) {
        printf("Aucune victime pour ce filtre !\n");
        return;
    }

    if (mode == 1) {
        printf("\n%s█%s Hommes   %s█%s Femmes\n\n", BLEU, NORMAL, ROSE, NORMAL);
    } else {
        printf("\n%s█%s Conducteurs   %s█%s Passagers   %s█%s Pietons\n\n",
               VERT, NORMAL, JAUNE, NORMAL, ROUGE, NORMAL);
    }

    // si on regroupe par tranche, les % sont plus gros donc on reduit un peu l echelle pr pas que la barre deborde
    int echelle = 1000;
    if (tranche > 1) {
        echelle = 300;
    }

    float pourcentage;

    // 2e parcours : on regroupe les maillons qui sont dans la meme tranche [debut, fin]
    courant = tete;
    while (courant != NULL) {
        int debut = (courant->age / tranche) * tranche; // ex: si tranche=5 et age=18 -> debut=15
        int fin = debut + tranche - 1;                  // -> fin=19 (tranche 15-19 ans)

        int nb = 0;
        int h = 0, f = 0;
        int cond = 0, pass = 0, piet = 0;

        // on additionne tous les ages de la liste qui rentrent dans [debut, fin]
        while (courant != NULL && courant->age <= fin) {
            nb += compter_age(courant, filtre_type, filtre_genre);
            if (mode == 1) {
                h += compter_age(courant, filtre_type, 1);
                f += compter_age(courant, filtre_type, 2);
            } else {
                cond += compter_age(courant, 1, filtre_genre);
                pass += compter_age(courant, 2, filtre_genre);
                piet += compter_age(courant, 3, filtre_genre);
            }
            courant = courant->suivant;
        }

        if (nb > 0) {
            pourcentage = nb * 100.0 / somme;

            if (tranche == 1) {
                printf("%3d ans     | %5.2f %% | ", debut, pourcentage);
            } else {
                printf("%3d-%3d ans | %5.2f %% | ", debut, fin, pourcentage);
            }

            if (mode == 1) {
                if (filtre_genre == 2) { h = 0; }
                if (filtre_genre == 1) { f = 0; }

                afficher_barre(h * echelle / somme, BLEU);
                afficher_barre(f * echelle / somme, ROSE);
            } else {
                if (filtre_type != 0 && filtre_type != 1) { cond = 0; }
                if (filtre_type != 0 && filtre_type != 2) { pass = 0; }
                if (filtre_type != 0 && filtre_type != 3) { piet = 0; }

                afficher_barre(cond * echelle / somme, VERT);
                afficher_barre(pass * echelle / somme, JAUNE);
                afficher_barre(piet * echelle / somme, ROUGE);
            }
            printf("\n");
        }
    }
}

void liberer_liste(NoeudAge *tete) { // libere tous les maillons de la liste chainee pr eviter les fuites memoire
    NoeudAge *tmp;

    while (tete != NULL) {
        tmp = tete->suivant; // on sauvegarde le suivant avant de free
        free(tete);
        tete = tmp;
    }
}

void lancer_mode_age(FILE *fichier) { // fct principale du mode AGE_DATA
    NoeudAge *tete = NULL;
    Ligne ligne;
    // lecture de tout le csv et construction de la liste triee
    while (lire_ligne(fichier, &ligne) == 1) {
        tete = inserer_age(tete, &ligne);
    }

    // menu interactif pour choisir la pyramide, les filtres et la tranche d age
    int choix = -1;

    while (choix != 0) {
        printf("\n--- Menu AGE_DATA ---\n");
        printf("1. Pyramide par genre (Hommes / Femmes)\n");
        printf("2. Pyramide par type d'usager (Conducteur / Passager / Pieton)\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");

        choix = lire_entier(0, 2);

        if (choix == 0) {
            printf("Fin du mode AGE_DATA.\n");
        } else if (choix == 1 || choix == 2) {
            int filtre_type = 0;
            int filtre_genre = 0;
            int tranche = 1;

            printf("Filtrer par type d'usager ? (0 = Tous, 1 = Conducteur, 2 = Passager, 3 = Pieton) : ");
            filtre_type = lire_entier(0, 3);

            printf("Filtrer par genre ? (0 = Tous, 1 = Homme, 2 = Femme) : ");
            filtre_genre = lire_entier(0, 2);

            printf("Taille des tranches d'age (1 = age par age, 5 = par 5 ans, 10 = par 10 ans...) : ");
            tranche = lire_entier(1, 100);

            pyramide(tete, choix, filtre_type, filtre_genre, tranche);
        } else {
            printf("Choix invalide.\n");
        }
    }
    liberer_liste(tete);
}
