#include "avl.h"

int max2(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

int min2(int a, int b) {
    if (a < b) {
        return a;
    }
    return b;
}

int max3(int a, int b, int c) {
    return max2(max2(a, b), c);
}

int min3(int a, int b, int c) {
    return min2(min2(a, b), c);
}

NoeudAccident *rotation_gauche(NoeudAccident *a) {
    NoeudAccident *pivot = a->droite;
    int eq_a = a->equilibre;
    int eq_p = pivot->equilibre;

    a->droite = pivot->gauche;
    pivot->gauche = a;

    a->equilibre = eq_a - max2(eq_p, 0) - 1;
    pivot->equilibre = min3(eq_a - 2, eq_a + eq_p - 2, eq_p - 1);
    return pivot;
}

NoeudAccident *rotation_droite(NoeudAccident *a) {
    NoeudAccident *pivot = a->gauche;
    int eq_a = a->equilibre;
    int eq_p = pivot->equilibre;

    a->gauche = pivot->droite;
    pivot->droite = a;

    a->equilibre = eq_a - min2(eq_p, 0) + 1;
    pivot->equilibre = max3(eq_a + 2, eq_a + eq_p + 2, eq_p + 1);

    return pivot;
}

NoeudAccident *double_rotation_gauche(NoeudAccident *a) {
    a->droite = rotation_droite(a->droite);
    return rotation_gauche(a);
}

NoeudAccident *double_rotation_droite(NoeudAccident *a) {
    a->gauche = rotation_gauche(a->gauche);
    return rotation_droite(a);
}

NoeudAccident *equilibrer_avl(NoeudAccident *a) {
    if (a == NULL) {
        return NULL;
    }
    if (a->equilibre >= 2) {
        if (a->droite->equilibre >= 0) {
            return rotation_gauche(a);
        } else {
            return double_rotation_gauche(a);
        }
    }
    else if (a->equilibre <= -2) {
        if (a->gauche->equilibre <= 0) {
            return rotation_droite(a);
        } else {
            return double_rotation_droite(a);
        }
    }
    return a;
}

void liberer_avl(NoeudAccident *racine) { // libere tt l avl en parcours postfixe (enfants -> victimes -> veh -> noeud)
    if (racine == NULL) {
        return;
    }

    liberer_avl(racine->gauche);
    liberer_avl(racine->droite);

    NoeudVehicule *veh = racine->vehicules;
    NoeudVehicule *tmp_veh;
    while (veh != NULL) {
        NoeudVictime *vic = veh->victimes;
        NoeudVictime *tmp_vic;
        while (vic != NULL) {
            tmp_vic = vic->suivant;
            free(vic);
            vic = tmp_vic;
        }
        tmp_veh = veh->suivant;
        free(veh);
        veh = tmp_veh;
    }

    free(racine);
}
