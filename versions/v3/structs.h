  #ifndef STRUCTS_H
#define STRUCTS_H

#include <stdbool.h>
#include <math.h>
#include "constants.h"

typedef struct InputBinaryNumber {
	int bits[INPUT_LENGTH];
} InputBinaryNumber;

typedef struct OutputBinaryNumber {
	int bits[OUTPUT_LENGTH];
} OutputBinaryNumber;

typedef struct InputActionMap {
	struct OutputBinaryNumber actions[ACTION_MAP_LENGTH];
} InputActionMap;

struct Cell; // forward

typedef struct Agent {
    int ID;
    int alive;       // 1 = alive, 0 = dead
    int hasWater;    // 1 = carrying water
    struct Cell* currentCell;
    int currentCellIndex;
	struct InputActionMap map;
	int mate;
} Agent;

typedef struct AgentList {
    int capacity;
    int size;
    Agent** list;
} AgentList;

typedef struct Cell {
    struct Cell* pLeftCell;
    struct Cell* pRightCell;
    int numBuckets;          // number of buckets available in the cell
    int fire;                // fire intensity in the cell
    AgentList* currentAgents;
    int cellIndex;           // index in CellList
	int bucketPlacedCount;
	int bucketPickedupCount;
} Cell;

typedef struct CellList {
    int capacity;
    int size;
    Cell** list;
} CellList;

#endif