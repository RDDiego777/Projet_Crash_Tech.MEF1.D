#include "crash_data.h"

VictimNode *createVictims(const Row *row) {
    VictimNode *v = malloc(sizeof(VictimNode));
    if (v == NULL) {
        printf("Erreur d'allocation memoire !\n");
        exit(1);
    }
    if (row->birth_year > 0 && row->year >= row->birth_year) {
        v->age = row->year - row->birth_year;
    } else {
        v->age = -1;
    }
    v->user_type = row->user_type;
    v->gender = row->gender;
    v->severity = row->severity;
    v->next = NULL;
    return v;
}

void addVictims(VehicleNode *ve, const Row *row) {
    if (ve == NULL) {
        return;
    }
    VictimNode *new = createVictims(row);
    new->next = ve->victims;
    ve->victims = new;
}

VehicleNode *AddVehicleAndVictim(VehicleNode *head, const Row *row) {
    VehicleNode *curr = head;
    while (curr != NULL) {
        if (strcmp(curr->vehicle_id, row->vehicle_id) == 0) {
            addVictims(curr, row);
            return head;
        }
        curr = curr->next;
    }

    VehicleNode *new = malloc(sizeof(VehicleNode));
    if (new == NULL) {
        printf("Erreur d'allocation memoire pour un vehicule.\n");
        exit(1);
    }
    strcpy(new->vehicle_id, row->vehicle_id);
    new->purpose = row->purpose;
    new->victims = NULL;
    addVictims(new, row);
    new->next = NULL;

    if (head == NULL) {
        return new;
    }
    curr = head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    curr->next = new;
    return head;
}

int compareCrash(int year1, int id1, int year2, int id2) {
    if (year1 < year2 || (year1 == year2 && id1 < id2)) {
        return -1;
    }
    else if (year1 > year2 || (year1 == year2 && id1 > id2)) {
        return 1;
    }
    else {
        return 0;
    }
}

CrashNode *createCrash(const Row *row) {
    CrashNode *crash = malloc(sizeof(CrashNode));
    if (crash == NULL) {
        printf("Erreur d'allocation memoire !\n");
        exit(1);
    }
    crash->year = row->year;
    crash->collision_id = row->collision_id;
    crash->balance = 0;
    crash->vehicles = NULL;
    crash->left = NULL;
    crash->right = NULL;
    return crash;
}

CrashNode *searchCrash(CrashNode *crash, int year, int collision_id) {
    if (crash == NULL) {
        return NULL;
    }
    if (compareCrash(year, collision_id, crash->year, crash->collision_id) == -1) {
        return searchCrash(crash->left, year, collision_id);
    }
    else if (compareCrash(year, collision_id, crash->year, crash->collision_id) == 1) {
        return searchCrash(crash->right, year, collision_id);
    }
    else {
        return crash;
    }
}

CrashNode *insertCrash(CrashNode *a, const Row *row, int *h) {
    if (a == NULL) {
        *h = 1;
        return createCrash(row);
    }
    else if (compareCrash(row->year, row->collision_id, a->year, a->collision_id) < 0) {
        a->left = insertCrash(a->left, row, h);
        *h = -*h;
    }
    else if (compareCrash(row->year, row->collision_id, a->year, a->collision_id) > 0) {
        a->right = insertCrash(a->right, row, h);
    }
    else {
        *h = 0;
        return a;
    }

    if (*h != 0) {
        a->balance = a->balance + *h;
        a = balance(a);
        if (a->balance == 0) {
            *h = 0;
        } else {
            *h = 1;
        }
    }
    return a;
}

void displayCrash(const CrashNode *crash) {
    printf("\n=== Accident %d - n°%d ===\n", crash->year, crash->collision_id);

    VehicleNode *veh = crash->vehicles;
    while (veh != NULL) {
        printf("  Vehicule %s (Motif trajet : %d) :\n", veh->vehicle_id, veh->purpose);

        VictimNode *vic = veh->victims;
        while (vic != NULL) {
            printf("    - ");

            switch (vic->user_type) {
                case 1: printf("Conducteur | "); break;
                case 2: printf("Passager | "); break;
                case 3: printf("Pieton | "); break;
                default: printf("Usager inconnu | "); break;
            }

            switch (vic->gender) {
                case 1: printf("Homme | "); break;
                case 2: printf("Femme | "); break;
                default: printf("Genre inconnu | "); break;
            }

            if (vic->age >= 0) {
                printf("%d ans | ", vic->age);
            } else {
                printf("Age inconnu | ");
            }

            switch (vic->severity) {
                case 1: printf("Indemne\n"); break;
                case 2: printf("Tue\n"); break;
                case 3: printf("Blesse grave\n"); break;
                case 4: printf("Blesse leger\n"); break;
                default: printf("Gravite inconnue\n"); break;
            }

            vic = vic->next;
        }
        veh = veh->next;
    }
    printf("===========================\n");
}

void run_crash_data(FILE *file) {
    CrashNode *avl = NULL;
    int h = 0;
    Row row;
    CrashNode *crash;

    while (read_row(file, &row) == 1) {         // creation de l'arbre
        crash = searchCrash(avl, row.year, row.collision_id);
        if (crash == NULL) {
            h = 0;
            avl = insertCrash(avl, &row, &h);
            crash = searchCrash(avl, row.year, row.collision_id);
        }
        crash->vehicles = AddVehicleAndVictim(crash->vehicles, &row);
    }

    int year = -1;
    while (year != 0) {
        printf("\nEntrez l'annee de l'accident (2005-2024, ou 0 pour quitter) : ");
        year = readInt(0, 2024);

        if (year == 0) {
            printf("Fin du mode CRASH_DATA.\n");
        }
        else if (year < 2005) {
            printf("Annee invalide. Veuillez choisir entre 2005 et 2024.\n");
        }
        else {
            printf("Entrez le numero de l'accident (collision_id) : ");
            int collision_id = readInt(1, 99999999);

            CrashNode *found = searchCrash(avl, year, collision_id);
            if (found == NULL) {
                printf("Accident %d - n°%d introuvable.\n", year, collision_id);
            } else {
                displayCrash(found);
            }
        }
    }

    free_avl(avl);
}
