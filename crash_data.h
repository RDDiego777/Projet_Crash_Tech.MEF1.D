#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csv.h"
#include "utils.h"
#include "avl.h"

VictimNode *createVictims(const Row *row);
void addVictims(VehicleNode *ve, const Row *row);
VehicleNode *AddVehicleAndVictim(VehicleNode *head, const Row *row);
int compareCrash(int year1, int id1, int year2, int id2);
CrashNode *createCrash(const Row *row);
CrashNode *searchCrash(CrashNode *crash, int year, int collision_id);
CrashNode *insertCrash(CrashNode *a, const Row *row, int *h);
void displayCrash(const CrashNode *crash);
void run_crash_data(FILE *file);

#endif
