#include "year_data.h"
#include "crash_data.h"
#include "age_data.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csv.h"

int main(int argc, char *argv[]){
    
    FILE *file = NULL;
    char header[200];

    if(argc!=3){
        printf("Utilisation : ./crashTech MODE fichier.csv \nMODE : YEAR_DATA, AGE_DATA ou CRASH_DATA\n");
        exit(1);
    }

    if (strcmp(argv[1], "YEAR_DATA") != 0 && strcmp(argv[1], "AGE_DATA") != 0 && strcmp(argv[1], "CRASH_DATA") != 0){
        printf("Choisir MODE : YEAR_DATA, AGE_DATA ou CRASH_DATA\n");
        exit(1);
    }
    
    file = fopen(argv[2], "r");                           
    if (file == NULL) {
        printf("Ouverture du fichier %s impossible\n", argv[2]);
        exit(1);
    }

    fgets(header, 200, file);

    if(strcmp(argv[1], "YEAR_DATA") == 0){
        run_year_data(file);
    }
    else if(strcmp(argv[1], "AGE_DATA"){
        run_age_data(file);
    }
    else{
        run_crash_data(file);
    }
    
    fclose(file);
    return 0;
}
