#include <stdio.h>
#include "csv.h"

int read_row(FILE *file, Row *row){
    int c, i;
    int nb_read;

    while (1) {                                             
        nb_read = fscanf(file, "%d;%d;", &row->year, &row->collision_id);
        if (nb_read == EOF) {                                
            return 0;   
        }

        if (nb_read == 2) {
            i = 0;
            c = fgetc(file);
            while (c != ';' && c != EOF && i < 15) {
                row->vehicle_id[i] = c;
                i++;
                c = fgetc(file);
            }
            row->vehicle_id[i] = '\0';

            nb_read = fscanf(file, "%d;%d;%d;%d;%d;%d", &row->location, &row->user_type, &row->severity, &row->gender, &row->birth_year, &row->purpose);
            if (nb_read == 6) {
                return 1;   
            }
        }

        c = fgetc(file);
        while (c != '\n' && c != EOF) {
            c = fgetc(file);
        }
    }
}
