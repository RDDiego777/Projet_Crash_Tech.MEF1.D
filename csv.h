#ifndef CSV_H
#define CSV_H

#include <stdio.h>  
#include<stdlib.h>

typedef struct {
    int year;
    int collision_id;
    char vehicle_id[16];
    int location;
    int user_type;// 1 conducteur, 2 passager, 3 pieton
    int severity; // 1 indemne, 2 tue, 3 blesse grave, 4 blesse leger
    int gender; // 1 homme, 2 femme
    int birth_year;
    int purpose;
} Row;


int read_row(FILE *file, Row *row);

#endif
