
#include "age_data.h"

AgeNode *createAge(int age){ // cree un nv maillon pr un age
    AgeNode *new = malloc(sizeof(AgeNode));
    if (new==NULL) {
        printf("Erreur d'allocation de mémoire.\n");
        exit(1);
    }

    new->age = age;
    new->next = NULL;
    // init du tab 4x3 a 0
    for (int i = 0; i<4; i++) {
        for (int j=0; j<3; j++) {
            new->tab[i][j] = 0;
        }
    }
    return new;
}

AgeNode *insertAge(AgeNode *head, const Row *row) {
    if (row->birth_year <= 0) {
        return head;
    }

    int age = row->year - row->birth_year; // calcul de l age au moment de l accident(on filtre les ages improbables)
    if (age<0 || age>123) {
        return head;
    }

    int ut = 0;
    if (row->user_type >= 1 && row->user_type <= 3) {
        ut = row->user_type;
    }

    int g = 0;
    if (row->gender==1 || row->gender == 2) {
        g = row->gender;
    }

    if (head == NULL || age < head->age) { // cas 1 : liste vide ou age plus petit que le 1er maillon -> insertion en tete
        AgeNode *new = createAge(age);
        new->tab[ut][g]++;
        new->next = head;
        return new;
    }

    if (head->age == age) { // cas 2 : c deja le 1er maillon -> on incremente juste la bonne case
        head->tab[ut][g]++;
        return head;
    }

    AgeNode *current = head; // cas 3 : on avance dans la liste tant que l age suivant est plus petit
    while (current->next != NULL && current->next->age < age) {
        current = current->next;
    }

    if (current->next != NULL && current->next->age == age) {
        current->next->tab[ut][g]++;
    } else {
        AgeNode *new_age =createAge(age);
        new_age->tab[ut][g]++;
        new_age->next =current->next;
        current->next =new_age;
    }

    return head;
}

int get_age_count(const AgeNode *node, int filter_type, int filter_gender) { // additionne les compteurs d un maillon selon les filtres choisis (0 = tout prendre)
    // parcours pr calculer le nb total de victimes correspondant au filtre
    int sum=0;
    for (int ut=0; ut<4; ut++) {
        for (int g=0; g<3; g++) {
            if (filter_type==0 || filter_type==ut) { // 0 = pas de filtre
                if (filter_gender == 0 || filter_gender == g) {
                    sum += node->tab[ut][g];
                }
            }
        }
    }
    return sum;
}

void pyramid(AgeNode *head, int mode, int filter_type, int filter_gender) {
    int sum = 0;
    AgeNode *current = head;
    while (current != NULL) {
        sum = sum + get_age_count(current, filter_type, filter_gender);
        current = current->next;
    }
    if (sum == 0) {
        printf("Aucune victime pour ce filtre ! \n");
        return;
    }

    float percent;
    int count;
 
    //parcours pour afficher chaque ligne d age
    current = head;
    while (current != NULL) {
        count = get_age_count(current, filter_type, filter_gender);
        percent = count * 100.0 / sum;

        printf("%3d ans | ", current->age);

        if (mode==1) {
            int h = get_age_count(current, filter_type, 1);
            int f = get_age_count(current, filter_type, 2);
            printf("Hommes : %4d  Femmes : %4d | ", h, f);
        } else if (mode==2) {
            int cond = get_age_count(current, 1, filter_gender);
            int pass = get_age_count(current, 2, filter_gender);
            int piet = get_age_count(current, 3, filter_gender);
            printf("Conducteurs : %4d  Passagers : %4d  Pietons : %4d | ", cond, pass, piet);
        }

        for (int k=0; k<(int)(percent * 2); k++) { // barre visuelle proportionnelle au %
            printf("#");
        }
        printf(" | %5.2f %%\n", percent);

        current = current->next;
    }
}

void freeList(AgeNode *head) { // libere tous les maillons de la liste chainee pr eviter les fuites memoire
    AgeNode *temp;

    while (head != NULL) {
        temp = head->next; // on sauvegarde le suivant avant de free
        free(head);
        head = temp;
    }
}

void run_age_data(FILE *file) { // fct principale du mode AGE_DATA
    AgeNode *head = NULL;
    Row row; 
    // lecture de tout le csv et construction de la liste triee
    while (read_row(file, &row) == 1) {
        head = insertAge(head, &row);
    }

    // menu interactif pour choisir la pyramide et les filtres
    int choice = -1;

    while (choice != 0) {
        printf("\n--- Menu AGE_DATA ---\n");
        printf("1. Pyramide par genre (Hommes / Femmes)\n");
        printf("2. Pyramide par type d'usager (Conducteur / Passager / Pieton)\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");

        choice = readInt(0, 2);

        if (choice == 0) {
            printf("Fin du mode AGE_DATA.\n");
        } else if (choice==1 || choice==2) {
            int filter_type=0;
            int filter_gender=0;
            printf("Filtrer par type d'usager ? (0 = Tous, 1 = Conducteur, 2 = Passager, 3 = Pieton) : ");

            filter_type = readInt(0, 3);

            printf("Filtrer par genre ? (0 = Tous, 1 = Homme, 2 = Femme) : ");
            filter_gender = readInt(0, 2);

            pyramid(head, choice, filter_type, filter_gender);
        } else {
            printf("Choix invalide.\n");
        }
    }
    freeList(head);
}




