#ifndef CELL_H
#define CELL_H

#include "structs.h"
#include <stdlib.h>
#include <stdio.h>

struct Cell* generateCell(struct Cell* pLeftCell, struct Cell* pRightCell, int numBuckets, int fire);
void addCell(struct CellList* cellList, struct Cell* pCell);
void initCells(struct CellList* cellList, int numInnerCells);

#endif