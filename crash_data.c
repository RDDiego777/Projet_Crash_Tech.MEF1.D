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

VehicleNode* addVictims(VehicleNode* ve, Row* row){
    if(ve==NULL){
        return NULL;
    }
    VictimNode* new=createVictims(row);
    new->next=ve->victims;
    ve->victims=new;
    return ve;
}

int compareCrash(int year1, int id1, int year2, int id2){   //Quel accident est plus grand 
    if(year1<year2 || (year1=year2 && id1<id2)){
        return -1;                    //accident1 plus petit dans l'avl
    }
    else if(year1>year2 || (year1=year2 && id1>id2)){
        return 1;
    }
    else{
        return 0;
    }

}

void run_crash_data(FILE *file) {
    (void)file;
    printf("Mode CRASH_DATA pas encore implemente.\n");
}
