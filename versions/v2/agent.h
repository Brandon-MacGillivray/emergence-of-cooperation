#ifndef AGENT_H
#define AGENT_H

#include <stdio.h>
#include <stdlib.h>

#include "structs.h"
#include "misc_tools.h"

struct Agent* generateAgent(int id, int alive, int hasWater, struct Cell* currentCell);
void addAgent(struct AgentList* agentList, struct Agent* pAgent);
void removeAgent(struct AgentList* agentList, struct Agent* pAgent);
void initAgents(struct AgentList* agentList, int numAgents);
void agentDies(struct Agent* agent);

void moveAgentLeft(struct Agent* pAgent);
void moveAgentRight(struct Agent* pAgent);
void AgentRandomMovement(struct Agent* agent);

void pickupBucket(struct Agent* agent, int direction);
void placeBucket(struct Agent* agent, int direction);
void agentRandomBucketAction(struct Agent* agent);
void agentStep(struct Agent* agent);
void setLocationOfAllAgents(struct AgentList* agentList, struct CellList* cellList, int index);

#endif