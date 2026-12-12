#include "year_data.h"
#include "crash_data.h"
#include "age_data.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csv.h"

int main(int argc, char *argv[]){
    
    FILE *fichier=NULL;
    char entete[200];

    if(argc!=3){
        printf("Utilisation : ./crashTech MODE fichier.csv \nMODE : YEAR_DATA, AGE_DATA ou CRASH_DATA\n");
        exit(1);
    }

    if (strcmp(argv[1], "YEAR_DATA")!=0 && strcmp(argv[1], "AGE_DATA")!=0 && strcmp(argv[1], "CRASH_DATA")!=0){
        printf("Choisir MODE : YEAR_DATA, AGE_DATA ou CRASH_DATA\n");
        exit(1);
    }
    
    fichier=fopen(argv[2], "r");                           
    if (fichier==NULL) {
        printf("Ouverture du fichier %s impossible\n", argv[2]);
        exit(1);
    }

    if (fgets(entete, 200, fichier) == NULL) {
    printf("Fichier vide ou illisible.\n");
    fclose(fichier);
    exit(1);
   }

    if(strcmp(argv[1], "YEAR_DATA")==0){
        lancer_mode_annee(fichier);
    }
    else if(strcmp(argv[1], "AGE_DATA")==0){
        lancer_mode_age(fichier);
    }
    else{
        lancer_mode_accident(fichier);
    }
    
    fclose(fichier);
    return 0;
}
