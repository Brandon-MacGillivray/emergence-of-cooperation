#ifndef CSV_UTILS_H
#define CSV_UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include "structs.h"

int csv_write(const char *filename);
int csv_append(const char* filename, int cycle, int agentsAlive, int bucketsHeld, int bucketsPlaced, int fireLevel);
int csv_read(const char *filename);

// Per-cycle: write a row containing agent counts per cell
void saveCellState(const char* filename, CellList* cellList);
// Per-cycle: write a row containing fire level per cell
void saveFireState(const char* filename, CellList* cellList);
// Per-cycle: write a row containing number of buckets per cell
void saveBucketState(const char* filename, CellList* cellList);
//
void savePlaceBucketActions(const char* filename, CellList* cellList);
//
void savePickedBucketActions(const char* filename, CellList* cellList);

// Global snapshots
void csv_save_global_agent_state(const char* filename, const AgentList* agents);
void csv_save_global_cell_state(const char* filename, const CellList* cells);
void csv_save_global_metadata(const char* filename, int last_cycle);
void csv_save_agent_action_maps(const char* filename, const AgentList* agents);

#endif // CSV_UTILS_H
