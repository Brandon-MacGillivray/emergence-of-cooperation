#include "cell.h"

struct Cell* generateCell(struct Cell* pLeftCell, struct Cell* pRightCell, int numBuckets, int fire) {
    struct Cell* tempCell = malloc(sizeof(struct Cell));
    tempCell->pLeftCell = pLeftCell;
    tempCell->pRightCell = pRightCell;
    tempCell->numBuckets = numBuckets;
    tempCell->fire = fire;
    tempCell->currentAgents = NULL;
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

void initCells(struct CellList* cellList, int numInnerCells) {
    // Create water cell
    addCell(cellList, generateCell(NULL, NULL, 2147483647, 0));

    // Create inner cells
    for (int i = 0; i < numInnerCells; i++) {
        addCell(cellList, generateCell(NULL, NULL, 0, 0));
    }

    // Create fire cell
    addCell(cellList, generateCell(NULL, NULL, 0, 100));

    // Link all cells bidirectionally
    for (int i = 0; i < cellList->size; i++) {
        if (i > 0) {
            cellList->list[i]->pLeftCell = cellList->list[i - 1];
        }
        if (i < cellList->size - 1) {
            cellList->list[i]->pRightCell = cellList->list[i + 1];
        }
    }

    // Allocate memory for currentAgents lists in each cell
    for (int i = 0; i < cellList->size; i++) {
        cellList->list[i]->currentAgents = malloc(sizeof(struct AgentList));
        cellList->list[i]->currentAgents->capacity = 2;
        cellList->list[i]->currentAgents->size = 0;
        cellList->list[i]->currentAgents->list =
            malloc(cellList->list[i]->currentAgents->capacity * sizeof(struct Agent*));
    }
}