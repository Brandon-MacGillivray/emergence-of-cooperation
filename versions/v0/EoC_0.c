#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

struct Agent {
    int ID;
    int alive;
    int hasWater;
    struct Cell* currentCell;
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
};

struct CellList {
    int capacity;
    int size;
    struct Cell** list;
};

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

struct Agent* generateAgent(int id, int alive, int hasWater, struct Cell* currentCell) {
    struct Agent* tempAgent = malloc(sizeof(struct Agent));
    tempAgent->ID = id;
    tempAgent->alive = alive;
    tempAgent->hasWater = hasWater;
    tempAgent->currentCell = currentCell;
    return tempAgent;
}

void addAgent(struct AgentList* agentList, struct Agent* pAgent) {
    if (agentList->size >= agentList->capacity) {
        agentList->capacity *= 2;
        struct Agent** tempList = realloc(agentList->list, agentList->capacity * sizeof(struct Agent*));
        if (tempList == NULL) {
            fprintf(stderr, "Realloc failed in addAgent\n");
            exit(EXIT_FAILURE);
        }
        agentList->list = tempList;
    }    
    agentList->list[agentList->size] = pAgent;
    agentList->size++;
}

void removeAgent(struct AgentList* agentList, struct Agent* pAgent) {
    int index = -1;
    // Find index of pAgent
    for (int i = 0; i < agentList->size; i++) {
        if (agentList->list[i] == pAgent) {
            index = i;
            break;
        }
    }
    if (index == -1) return; // agent not found
    // Shift remaining elements left
    for (int i = index; i < agentList->size - 1; i++) {
        agentList->list[i] = agentList->list[i + 1];
    }
    agentList->size--;
}

void initAgents(struct AgentList* agentList, int numAgents) {
    for (int i = 0; i < numAgents; i++) {
        addAgent(agentList, generateAgent(i, 1, 0, NULL));
    }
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

void setLocationOfAllAgents(struct AgentList* agentList, struct CellList* cellList, int index) {
    // set location of all agents to first cell
    for (int i = 0; i < agentList->size; i++) {
        agentList->list[i]->currentCell = cellList->list[index];
        addAgent(cellList->list[index]->currentAgents, agentList->list[i]);
    }
}

void agentDies(struct Agent* agent) {
    removeAgent(agent->currentCell->currentAgents, agent);
    agent->currentCell = NULL;
    agent->alive = 0;
    
}

void moveAgentLeft(struct Agent* pAgent) {
    struct Cell* oldCell = pAgent->currentCell;
    struct Cell* newCell = oldCell->pLeftCell;
    if (newCell != NULL) {
        if (newCell->fire > 0) {
            agentDies(pAgent);
        } else {
            removeAgent(oldCell->currentAgents, pAgent);
            pAgent->currentCell = newCell;
            addAgent(newCell->currentAgents, pAgent);
        }
    }
}


void moveAgentRight(struct Agent* pAgent) {
    struct Cell* oldCell = pAgent->currentCell;
    struct Cell* newCell = oldCell->pRightCell;
    if (newCell != NULL) {
        if (newCell->fire > 0) {
            agentDies(pAgent);
        } else {
            removeAgent(oldCell->currentAgents, pAgent);
            pAgent->currentCell = newCell;
            addAgent(newCell->currentAgents, pAgent);
        }
    }
}

int compareAgentIDs(const void* a, const void* b) {
    struct Agent* agentA = *(struct Agent**)a;
    struct Agent* agentB = *(struct Agent**)b;
    return agentA->ID - agentB->ID;
}

void printState(struct CellList* cellList, int currentCycle, int totalCycles) {
    system("clear"); // or "cls" on Windows

    int totalAgentsAlive = 0;
    int totalBuckets = 0;
    int totalFire = 0;

    printf("\n====== SIMULATION STATE (Cycle %d / %d) ======\n\n", currentCycle, totalCycles);

    for (int i = 0; i < cellList->size; i++) {
        struct Cell* cell = cellList->list[i];

        // char type = 'I';
        // if (i == 0) type = 'W';
        // else if (i == cellList->size - 1) type = 'F';

        int agentsInCell = cell->currentAgents->size;
        totalAgentsAlive += agentsInCell;
        totalBuckets += cell->numBuckets;
        totalFire += cell->fire;

        // printf("Cell %2d [%c] | Agents: %2d | Buckets: %3d | Fire: %3d | ",
               // i, type, agentsInCell, cell->numBuckets, cell->fire);
               
        // qsort(cell->currentAgents->list, agentsInCell, sizeof(struct Agent*), compareAgentIDs);
        
        // for (int j = 0; j < agentsInCell; j++) {
            // struct Agent* agent = cell->currentAgents->list[j];
            // if (agent != NULL && agent->alive == 1 && agent->currentCell == cell) {
                // printf("%d ", agent->ID);
            // }
        // }

        printf("\n");
    }

    printf("\n--- GLOBAL STATS ---\n");
    printf("Total Alive Agents: %d\n", totalAgentsAlive);
    printf("Total Buckets:      %d\n", totalBuckets);
    printf("Total Fire Level:   %d\n", totalFire);
    printf("------------------------------\n");
}



int returnRandom(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void AgentRandomMovement(struct Agent* agent) {
    int meh = returnRandom(0,1);
    if (meh == 0) {
        moveAgentLeft(agent);
    }
    else {
        moveAgentRight(agent);
    }
}

void pickupBucket(struct Agent* agent, int direction) {
    // 0 -> left, 1 -> middle, 2 -> right
    if (agent->hasWater == 0) {
        
        if (direction == 0 && agent->currentCell->pLeftCell != NULL) {
            if (agent->currentCell->pLeftCell->numBuckets > 0) {
                agent->currentCell->pLeftCell->numBuckets--;
                agent->hasWater = 1;
            }
        }
        else if (direction == 1) {
            if (agent->currentCell->numBuckets > 0) {
                agent->currentCell->numBuckets--;
                agent->hasWater = 1;
            }
        }
        else if (direction == 2 && agent->currentCell->pRightCell != NULL) {
            if (agent->currentCell->pRightCell->numBuckets > 0) {
                agent->currentCell->pRightCell->numBuckets--;
                agent->hasWater = 1;
            }
        }
        else {}
    }
}

void placeBucket(struct Agent* agent, int direction) {
    // 0 -> left, 1 -> middle, 2 -> right
    if (agent->hasWater == 1) {
        
        if (direction == 0 && agent->currentCell->pLeftCell != NULL) {
            if (agent->currentCell->pLeftCell->fire > 0) {
                agent->currentCell->pLeftCell->fire--;
                agent->hasWater = 0;
            } else {
                agent->currentCell->pLeftCell->numBuckets++;
                agent->hasWater = 0;
            }
        }
        else if (direction == 1) {
            if (agent->currentCell->fire > 0) {
                agent->currentCell->fire--;
                agent->hasWater = 0;
            } else {
                agent->currentCell->numBuckets++;
                agent->hasWater = 0;
            }
        }
        else if (direction == 2 && agent->currentCell->pRightCell != NULL) {
            if (agent->currentCell->pRightCell->fire > 0) {
                agent->currentCell->pRightCell->fire--;
                agent->hasWater = 0;
            } else {
                agent->currentCell->pRightCell->numBuckets++;
                agent->hasWater = 0;
            }
        }
        else {}
    }
}

// TODO: check to see if agent is alive
void agentRandomBucketAction(struct Agent* agent) {
    // 1 -> attempt place, 0 -> attempt pickup
    if (returnRandom(0,1) == 1) {
        placeBucket(agent, returnRandom(0,2));
    } else {
        pickupBucket(agent, returnRandom(0,2));
    }
}

void agentStep(struct Agent* agent) {
    if (agent->alive == 1) {
        agentRandomBucketAction(agent);
        AgentRandomMovement(agent);
    }
}

///////////////////////////// MAIN /////////////////////////////

struct AgentList* globalAgentList;
struct CellList* globalCellList;

int numInnerCells = 8;
int numAgents = 1000;

int numCycles = 100;

int main()
{
    srand(time(0));
    
    // declare list of agents
    globalAgentList = malloc(sizeof(struct AgentList));
    globalAgentList->capacity = 2;
    globalAgentList->size = 0;
    globalAgentList->list = malloc(globalAgentList->capacity * sizeof(struct Agent*));
    // declare list of cells
    globalCellList = malloc(sizeof(struct CellList));
    globalCellList->capacity = 2;
    globalCellList->size = 0;
    globalCellList->list = malloc(globalCellList->capacity * sizeof(struct Cell*));
    // init all cells
    initCells(globalCellList, numInnerCells);
    // init all agents
    initAgents(globalAgentList, numAgents);
    // set location
    setLocationOfAllAgents(globalAgentList, globalCellList, 0);
    
    for (int j = 0; j < numCycles; j++) {
        for (int i = 0 ; i < globalAgentList->size; i++) {
            if (globalAgentList->list[i]->alive == 1) {
                agentStep(globalAgentList->list[i]);
            }
        } 
        printState(globalCellList, j+1, numCycles);
    }
    
    
    
    
    
    // CLEANUP
    for (int i = 0; i < globalAgentList->size; i++) {
        free(globalAgentList->list[i]);
    }
    free(globalAgentList->list);
    free(globalAgentList);

    for (int i = 0; i < globalCellList->size; i++) {
        free(globalCellList->list[i]->currentAgents->list);
        free(globalCellList->list[i]->currentAgents);
        free(globalCellList->list[i]);
    }
    free(globalCellList->list);
    free(globalCellList);
    
    return 0;
}
