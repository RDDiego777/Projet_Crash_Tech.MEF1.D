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

int getheight(const CrashNode *node) {
    if (node==NULL) {
        return 0 ;
    }
    return node->height ;
}



int getbalance(const CrashNode *node) {
    if (node==NULL) {
        return 0 ;
    }
    return getheight(node->left) - getheight(node->right) ;
}

