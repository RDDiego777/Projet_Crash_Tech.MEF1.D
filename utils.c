#include "utils.h"

int lire_entier(int min, int max) {
    int valeur;
    int ok;
    int c;

    do {
        ok = scanf("%d", &valeur); // renvoie 1 si c bien un entier

        // on vide le buffer clavier jusqu a entree pr eviter boucle infinie
        c = getchar();
        while (c != '\n' && c != EOF) {
            c = getchar();
        }

        if (ok != 1 || valeur < min || valeur > max) { // verif que c un entier et qu il est bien ds [min, max]
            printf("Saisie invalide, entrez un nombre entre %d et %d : ", min, max);
            ok = 0; // on force ok a 0 pr refaire un tour de boucle
        }
    } while (ok != 1);

    return valeur;
}
