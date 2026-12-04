#ifndef AVL_H
#define AVL_H

typedef struct VictimNode {
int age ;
int user_type ;
int gender ;
int severity ;
struct VictimNode* next ;
} VictimNode ;

typedef struct VehicleNode {
    char vehicle_id[16];
    int purpose;
    VictimNode *victims;
    struct VehicleNode *next;
} VehicleNode;

#endif
