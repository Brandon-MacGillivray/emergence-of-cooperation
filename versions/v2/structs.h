#ifndef STRUCTS_H
#define STRUCTS_H

struct Agent {
    int ID;
    int alive;
    int hasWater;
    struct Cell* currentCell;
    int currentCellIndex;
};

struct AgentList {
    int capacity;
    int size;
    struct Agent** list;
};

struct Cell {
    struct Cell* pLeftCell;
    struct Cell* pRightCell;
    int numBuckets;
    int fire;
    struct AgentList* currentAgents;
    int cellIndex;
};

struct CellList {
    int capacity;
    int size;
    struct Cell** list;
};

#endif