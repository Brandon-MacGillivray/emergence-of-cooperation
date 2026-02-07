#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include "misc_tools.h"
#include "csv_utils.h"
#include "structs.h"
#include "agent.h"
#include "cell.h"

struct AgentList* globalAgentList;
struct CellList* globalCellList;

int numInnerCells = 8;
int numAgents = 1000;
int numCycles = 100;

char fn[] = "data.csv";

void setup() {
    srand(time(NULL));
    
    csv_write(fn);
    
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
}

void cleanup() {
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
}

///////////////////////////// MAIN /////////////////////////////

int main()
{
    
    setup();
    
    for (int j = 0; j < numCycles; j++) {
        for (int i = 0 ; i < globalAgentList->size; i++) {
            if (globalAgentList->list[i]->alive == 1) {
                agentStep(globalAgentList->list[i]);
            }
        } 
        saveState(fn, globalCellList, j+1, numCycles);
    }
    
    cleanup();
    
    return 0;
}
