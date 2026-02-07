#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

#include "misc_tools.h"
#include "csv_utils.h"
#include "structs.h"
#include "agent.h"
#include "cell.h"

#define CELL_TOKEN_COUNT 3

struct AgentList* globalAgentList;
struct CellList* globalCellList;

int numInnerCells = 8;
int numAgents = 100;
int numCycles = 100;

char fn[] = "data.csv";
char agentFilename[] = "agents.csv";
char cellFilename[] = "cells.csv";
char metadataFilename[] = "metadata.csv";

void freeAgentList(struct AgentList* agentList) {
    for (int i = 0; i < globalAgentList->size; i++) {
        free(globalAgentList->list[i]);
    }
    free(globalAgentList->list);
    free(globalAgentList);
}

void freeCellList(struct CellList* cellList) {
    for (int i = 0; i < globalCellList->size; i++) {
        free(globalCellList->list[i]->currentAgents->list);
        free(globalCellList->list[i]->currentAgents);
        free(globalCellList->list[i]);
    }
    free(globalCellList->list);
    free(globalCellList);
}

void cleanup() {
    freeAgentList(globalAgentList);
    freeCellList(globalCellList);
}

void setIndexBatch(struct CellList* cellList) {
    
    for (int i = 0; i < globalCellList->size; i++) {
        globalCellList->list[i]->cellIndex = i; // update cell index
        
        for (int j = 0; j < globalCellList->list[i]->currentAgents->size; j++) {
            globalCellList->list[i]->currentAgents->list[j]->currentCellIndex = i;
        }
    }
}

int csv_saveGLobalAgentState(char newWrite, const char* agentFilename, struct AgentList* agentList) {
        
    if (newWrite == 'w') {
        // write file
        FILE* fp = fopen(agentFilename, "w");
        if (!fp) {
            perror("error opening file for writing");
            return 1;
        }
        fprintf(fp, "id,alive,hasWater,currentCellIndex\n");
        fclose(fp);
    }
    
    // append
    FILE* fp = fopen(agentFilename, "a");
    if (!fp) {
        perror("error opening file for appending");
        return 1;
    }
    // for every agent
    for (int i = 0; i < agentList->size; i++) {
        struct Agent* agent = agentList->list[i];
        fprintf(fp, "%d,%d,%d,%d\n", agent->ID, agent->alive, agent->hasWater, agent->currentCellIndex);
    }
    fclose(fp);
    return 0;
}

int csv_saveGlobalCellState(char newWrite, const char* cellFilename, struct CellList* cellList) {
    
    if (newWrite == 'w') {
        FILE* fp = fopen(cellFilename, "w");
        if (!fp) {
            perror("error opening file for writing");
            return 1;
        }
        fprintf(fp, "numBuckets,fire,cellIndex\n");
        fclose(fp);
    }
    
    FILE* fp = fopen(cellFilename, "a");
    if (!fp) {
        perror("error opening file for appending");
        return 1;
    }
    for (int i = 0; i < cellList->size; i++) {
        struct Cell* cell = cellList->list[i];
        fprintf(fp, "%d,%d,%d\n", cell->numBuckets, cell->fire, cell->cellIndex);
    }
    fclose(fp);
    return 0;
}

int csv_saveGlobalMetadata(const char* metadataFilename, int currentCycle) {
    
    FILE* fp = fopen(metadataFilename, "w");
    if (!fp) {
        perror("error opening file for writing");
        return 1;
    }
    fprintf(fp,"numInnerCells,numTotalAgents,numCycles,currentCycle\n");
    fclose(fp);
    
    FILE* fp1 = fopen(metadataFilename, "a");
    if (!fp1) {
        perror("error opening file for appending");
        return 1;
    }
    fprintf(fp1, "%d,%d,%d,%d\n", numInnerCells, numAgents, numCycles, currentCycle);
    fclose(fp1);
}


int csv_readLine(FILE* file, char* line, size_t lineSize) {
    if (fgets(line, lineSize, file)) {
        line[strcspn(line, "\n")] = '\0';
        return 0;
    } else {
        return 1;
    }
}


void loadCells() {
    char buffer[1024];
    char* tokens[CELL_TOKEN_COUNT];
    
    freeCellList(globalCellList);
    
    FILE* file = fopen(cellFilename, "r");
    if (file == NULL) {
        perror("unable to open file");
        return;
    }
    
    while (csv_readLine(file, buffer, sizeof(buffer)) == 0) {
        char* token = strtok(buffer, ",");
        int i = 0;
        while(token != NULL && i < CELL_TOKEN_COUNT) {
            tokens[i++] = token;
            token = strtok(NULL, ",");
        }
        
        if (i == CELL_TOKEN_COUNT) {
            int cellNumBuckets = atoi(tokens[0]);
            int cellFire = atoi(tokens[1]);
            int cellIndex = atoi(tokens[2]);
            
            addCell(globalCellList, generateCell(cellNumBuckets, cellFire, cellIndex));
        } else {
            printf("warning, wrong number of tokens\n");
        }
    }
    fclose(file);
}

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

void debugPrintCellsAndAgents(struct CellList* cellList, struct AgentList* agentList) {
    printf("==== CELL STRUCTURE ====\n");
    for (int i = 0; i < cellList->size; i++) {
        struct Cell* cell = cellList->list[i];
        printf("Cell[%d]: buckets=%d, fire=%d, index=%d\n",
               i, cell->numBuckets, cell->fire, cell->cellIndex);
        printf("  Left:  %s\n", cell->pLeftCell ? "OK" : "NULL");
        printf("  Right: %s\n", cell->pRightCell ? "OK" : "NULL");
        if (cell->currentAgents) {
            printf("  Agents in cell: %d\n", cell->currentAgents->size);
        } else {
            printf("  currentAgents: NULL\n");
        }
    }

    printf("\n==== AGENT STRUCTURE ====\n");
    for (int i = 0; i < agentList->size; i++) {
        struct Agent* agent = agentList->list[i];
        printf("Agent[%d]: alive=%d, hasWater=%d, cellIndex=%d\n",
               agent->ID, agent->alive, agent->hasWater, agent->currentCellIndex);
        if (agent->currentCell) {
            printf("  Current cell: %p (index %d)\n", (void*)agent->currentCell, agent->currentCell->cellIndex);
            printf("  Left:  %s\n", agent->currentCell->pLeftCell ? "OK" : "NULL");
            printf("  Right: %s\n", agent->currentCell->pRightCell ? "OK" : "NULL");
        } else {
            printf("  currentCell: NULL\n");
        }
    }
}


///////////////////////////// MAIN /////////////////////////////

int main()
{
    
    int currentCycle = 0;
	
    setup();
	
	// debugPrintCellsAndAgents(globalCellList, globalAgentList); 
    
    for (int j = 0; j < numCycles; j++) {
        for (int i = 0 ; i < globalAgentList->size; i++) {
            if (globalAgentList->list[i]->alive == 1) {
                agentStep(globalAgentList->list[i]);
            }
        } 
        // saveState(fn, globalCellList, j+1, numCycles);
        saveCellState(fn, globalCellList);
        currentCycle = j;
    }
    
    setIndexBatch(globalCellList);
    csv_saveGLobalAgentState('w', agentFilename, globalAgentList);
    csv_saveGlobalCellState('w', cellFilename, globalCellList);
    csv_saveGlobalMetadata(metadataFilename, currentCycle);
    
    cleanup();
    
    return 0;
}
