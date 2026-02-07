#include "cell.h"

struct Cell* generateCell(int numBuckets, int fire, int cellIndex) {
    struct Cell* tempCell = malloc(sizeof(struct Cell));
    tempCell->numBuckets = numBuckets;
    tempCell->fire = fire;
    tempCell->currentAgents = NULL;
    tempCell->cellIndex = cellIndex;
	tempCell->pLeftCell = NULL;
	tempCell->pRightCell = NULL;
    return tempCell;
}

void addCell(struct CellList* cellList, struct Cell* pCell) {
    if (cellList->size >= cellList->capacity) {
        cellList->capacity *= 2;
        struct Cell** tempList = realloc(cellList->list, cellList->capacity * sizeof(struct Cell*));
        if (tempList == NULL) {
            fprintf(stderr, "Realloc failed in addCell\n");
            exit(EXIT_FAILURE);
        }
        cellList->list = tempList;
    }    
    cellList->list[cellList->size] = pCell;
    cellList->size++;
}

void linkCells(struct CellList* cellList) {
    if (cellList->size == 0) return;

    // Explicitly set endpoints
    cellList->list[0]->pLeftCell = NULL;
    cellList->list[cellList->size - 1]->pRightCell = NULL;

    for (int i = 0; i < cellList->size; i++) {
        if (i > 0) {
            cellList->list[i]->pLeftCell = cellList->list[i - 1];
        }
        if (i < cellList->size - 1) {
            cellList->list[i]->pRightCell = cellList->list[i + 1];
        }
    }
}

void allocCellListAgentLists(struct CellList* cellList) {
	for (int i = 0; i < cellList->size; i++) {
        cellList->list[i]->currentAgents = malloc(sizeof(struct AgentList));
        cellList->list[i]->currentAgents->capacity = 2;
        cellList->list[i]->currentAgents->size = 0;
        cellList->list[i]->currentAgents->list =
            malloc(cellList->list[i]->currentAgents->capacity * sizeof(struct Agent*));
    }
}

void asCELLemble(struct CellList* cellList, int numInnerCells) {
	// Create water cell
    addCell(cellList, generateCell(2147483647, 0, -1));

    // Create inner cells
    for (int i = 0; i < numInnerCells; i++) {
        addCell(cellList, generateCell(0, 0, -1));
    }

    // Create fire cell
    addCell(cellList, generateCell(0, 100, -1));
}

void initCells(struct CellList* cellList, int numInnerCells) {
	asCELLemble(cellList, numInnerCells);
    linkCells(cellList);
	allocCellListAgentLists(cellList);
}