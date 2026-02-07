#ifndef CELL_H
#define CELL_H

#include "structs.h"
#include <stdlib.h>
#include <stdio.h>

struct Cell* generateCell(int numBuckets, int fire, int cellIndex);
void addCell(struct CellList* cellList, struct Cell* pCell);
void linkCells(struct CellList* cellList);
void allocCellListAgentLists(struct CellList* cellList);
void asCELLemble(struct CellList* cellList, int numInnerCells);
void initCells(struct CellList* cellList, int numInnerCells);

#endif