#include "agent.h"

struct Agent* generateAgent(int id, int alive, int hasWater, struct Cell* currentCell) {
    struct Agent* tempAgent = malloc(sizeof(struct Agent));
    tempAgent->ID = id;
    tempAgent->alive = alive;
    tempAgent->hasWater = hasWater;
    tempAgent->currentCell = currentCell;
    tempAgent->currentCellIndex = -1;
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

void agentDies(struct Agent* agent) {
    if (agent->currentCell != NULL && agent->currentCell->currentAgents != NULL) {
        removeAgent(agent->currentCell->currentAgents, agent);
    }
    agent->currentCell = NULL;
    agent->currentCellIndex = -1;
    agent->alive = 0;
}

void moveAgentLeft(struct Agent* pAgent) {
    if (pAgent->currentCell == NULL) {
        printf("ERROR: moveAgentLeft called on agent ID %d with NULL currentCell\n", pAgent->ID);
        return;
    }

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
    if (pAgent->currentCell == NULL) {
        printf("ERROR: moveAgentRight called on agent ID %d with NULL currentCell\n", pAgent->ID);
        return;
    }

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
    if (agent->hasWater == 0 && agent->currentCell != NULL) {
        
        if (direction == 0) {  // Left
            struct Cell* left = agent->currentCell->pLeftCell;
            if (left != NULL && left->numBuckets > 0) {
                left->numBuckets--;
                agent->hasWater = 1;
            }
        }
        else if (direction == 1) {  // Middle
            if (agent->currentCell->numBuckets > 0) {
                agent->currentCell->numBuckets--;
                agent->hasWater = 1;
            }
        }
        else if (direction == 2) {  // Right
            struct Cell* right = agent->currentCell->pRightCell;
            if (right != NULL && right->numBuckets > 0) {
                right->numBuckets--;
                agent->hasWater = 1;
            }
        }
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

void setLocationOfAllAgents(struct AgentList* agentList, struct CellList* cellList, int index) {
    // set location of all agents to first cell
		
    for (int i = 0; i < agentList->size; i++) {
        agentList->list[i]->currentCell = cellList->list[index];
        addAgent(cellList->list[index]->currentAgents, agentList->list[i]);
    }
}