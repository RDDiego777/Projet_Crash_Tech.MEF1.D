#include "crash_data.h"

VictimNode* createVictims(Row* row){
    VictimNode* v=malloc(sizeof(VictimNode));
    if(v==NULL){
        printf("erreur d'allocation !");
        exit(1);
    }
    v->age=row->year-row->birth_year;
    v->user_type=row->user_type;
    v->gender=row->gender;
    v->severity=row->severity;
    v->next=NULL;
    return v;
}

void addVictims(VehicleNode* ve, Row* row){
    if(ve==NULL){
        return;
    }
    VictimNode* new=createVictims(row);
    new->next=ve->victims;
    ve->victims=new;
    
}

VehicleNode *AddVehicleAndVictim(VehicleNode *head, const Row *row) {
    VehicleNode *curr = head ;
    while (curr!=NULL) {
        if (strcmp(curr->vehicle_id, row->vehicle_id)==0) {
            addVictims(curr, row) ;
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
    new->victims = NULL;
    addVictims(new, row);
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

int compareCrash(int year1, int id1, int year2, int id2){   //Quel accident est plus grand 
    if(year1<year2 || (year1==year2 && id1<id2)){
        return -1;                    //accident1 plus petit dans l'avl
    }
    else if(year1>year2 || (year1==year2 && id1>id2)){
        return 1;
    }
    else{
        return 0;
    }

}


CrashNode* createCrash(Row* row){
    CrashNode* crash=malloc(sizeof(CrashNode));
    if(crash==NULL){
        printf("erreur d'allocation !");
        exit(1);
    }
    crash->year=row->year;
    crash->collision_id=row->collision_id;
    crash->balance=0;
    crash->vehicles=NULL;
    crash->left=NULL;
    crash->right=NULL;
    return crash;

}

CrashNode* searchCrash(CrashNode* crash, int year, int collision_id){
    if(crash==NULL){
        return NULL;
    }
    if(compareCrash(year, collision_id, crash->year, crash->collision_id)==-1){
        return searchCrash(crash->left, year, collision_id);
    }
    else if(compareCrash(year, collision_id, crash->year, crash->collision_id)==1){
        return searchCrash(crash->right, year, collision_id);
    }
    else{
        return crash;
    }

}

CrashNode *insertCrash(CrashNode *a, Row *row, int *h) {
    if (a == NULL) {
        *h = 1;                                  
        return createCrash(row);
    } else if (compareCrash(row->year, row->collision_id, a->year, a->collision_id) < 0) {
        a->left = insertCrash(a->left, row, h);
        *h = -*h;                                 
    } else if (compareCrash(row->year, row->collision_id, a->year, a->collision_id) > 0) {
        a->right = insertCrash(a->right, row, h);
    } else {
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

void run_crash_data(FILE *file) {
   void run_crash_data(FILE *file){
    CrashNode *avl=NULL;
    int h;
    Row row;
    CrashNode *crash;
    while(read_row(file, &row)==1){                                                //construction de l'arbre  
        crash=searchCrash(avl, row.year, row.collision_id);
        if(crash==NULL){
            h=0;
            avl=insertCrash(avl, &row, &h);
            crash=searchCrash(avl, row.year, row.collision_id);
        }
        crash->vehicles=AddVehicleAndVictim(crash->vehicles, &row);
    }
}
}
