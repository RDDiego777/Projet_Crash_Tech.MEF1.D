#include <stdio.h>
#include "avl.h"

VehicleNode *AddVehicleAndVictim(VehicleNode *head, const Row *row) {
    VehicleNode *curr = head ;
    while (curr!=NULL) {
        if (strcmp(curr->vehicle_id, row->vehicle_id)==0) {
            curr->victims = addVictims(curr->victims, row) ;
            return head ;
        }
        curr = curr->next ;
    }
    VehicleNode *new = malloc(sizeof(VehicleNode)) ;
    if (new==NULL) {
        printf("Erreur d'allocation memoire pour un vehicule.\n") ;
        exit(1) ;
    }
    strcpy(new->vehicle_id, row->vehicle_id) ;
    new->purpose = row->purpose ;
    new->victims = addVictims(NULL, row) ;
    new->next = NULL ;

    if (head==NULL) {
        return new ;
    }
    curr = head ;
    while (curr->next != NULL) {
        curr = curr->next ;
    }
    curr->next = new ;
    return head ;

}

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

int getbalance(const CrashNode *node) {
    if (node==NULL) {
        return 0 ;
    }
    return getheight(node->left) - getheight(node->right) ;
}

CrashNode *rotateLeft(CrashNode *a) {
    CrashNode *pivot = a->right;
    a->right = pivot->left;
    pivot->left = a;
    int eq_a = a->balance;
    int eq_p = pivot->balance;
    a->balance = eq_a - max2(eq_p, 0) - 1;
    pivot->balance = min3(eq_a - 2, eq_a + eq_p - 2, eq_p - 1);
    return pivot;
}

CrashNode* rotate_right(CrashNode *a) {
    CrashNode *pivot = a->left ;
    int eq_a = a->balance ;
    int eq_p = pivot->balance ;

    a->left = pivot->right ;
    pivot->right = a ;

    a->balance = eq_a - min2(eq_p,0) + 1;
    pivot->balance = max3(eq_a + 2, eq_a + eq_p + 2, eq_p + 1) ;

    return pivot ;

}
