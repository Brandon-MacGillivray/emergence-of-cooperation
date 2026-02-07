#ifndef CSV_UTILS_H
#define CSV_UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include "structs.h"

int csv_write(const char *filename);

int csv_append(const char* filename, int cycle, int agentsAlive, int bucketsHeld, int bucketsPlaced, int fireLevel);

int csv_read(const char *filename);

void saveState(const char* filename, struct CellList* cellList, int currentCycle, int totalCycles);

void saveCellState(const char* filename, struct CellList* cellList);

#endif // CSV_UTILS_H