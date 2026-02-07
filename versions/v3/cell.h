#ifndef CELL_H
#define CELL_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#include "structs.h"
#include "constants.h"
#include "agent.h"

// Construction / destruction
Cell* cell_create(int numBuckets, int fire, int cellIndex);
void  cell_destroy(Cell* c);

// List management for cells
CellList* cell_list_create(int initial_capacity);
void      cell_list_free(CellList* list);

// Topology helpers
void linkCells(CellList* cellList);
Cell* cell_neighbor(Cell* c, int dir); // dir: -1 left, +1 right, 0 self (returns c)

// Occupancy management (only Cell should mutate currentAgents)
void cell_agent_enter(Cell* c, Agent* a);
void cell_agent_leave(Cell* c, Agent* a);
void cell_transfer_agent(Cell* from, Cell* to, Agent* a);

// Terrain rules
bool cell_can_enter(Cell* c);
void cell_on_enter(Cell* c, Agent* a); // may kill agent

// Bucket interactions
bool cell_try_take_bucket(Cell* c);                     // decrements if possible
bool cell_try_place_bucket(Cell* c);                    // reduces fire or adds bucket

// Bulk helpers
void cell_list_reindex(CellList* list);

// World assembly
void asCELLemble(CellList* cellList, int numInnerCells);
void initCells(CellList* cellList, int numInnerCells);

// Fire dynamics
void cell_fire_step(CellList* cellList);

#endif
