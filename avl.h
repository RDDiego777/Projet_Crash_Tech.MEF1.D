#ifndef AVL_H
#define AVL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csv.h"

// 3e etage : liste chainee des victimes d un vehicule
typedef struct VictimNode {
    int age;
    int user_type;
    int gender;
    int severity;
    struct VictimNode *next;
} VictimNode;

// 2e etage : liste chainee des vehicules impliques dans un accident
typedef struct VehicleNode {
    char vehicle_id[16];
    int purpose;
    VictimNode *victims;
    struct VehicleNode *next;
} VehicleNode;

// 1er etage : noeud de l avl = 1 accident unique
typedef struct CrashNode {
    int year;
    int collision_id;
    int balance;
    VehicleNode *vehicles;
    struct CrashNode *left;
    struct CrashNode *right;
} CrashNode;

int max2(int a, int b);
int min2(int a, int b);
int max3(int a, int b, int c);
int min3(int a, int b, int c);

CrashNode *rotate_left(CrashNode *a);
CrashNode *rotate_right(CrashNode *a);
CrashNode *double_rotate_left(CrashNode *a);
CrashNode *double_rotate_right(CrashNode *a);
CrashNode *balance(CrashNode *a);
void free_avl(CrashNode *root);

#endif
