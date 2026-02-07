#ifndef AGENT_H
#define AGENT_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "structs.h"
#include "misc_tools.h"
#include "cell.h"

extern int lastID;

// Construction / destruction
Agent* agent_create(int id, Cell* currentCell);
void   agent_destroy(Agent* a);

// Global agent list management
AgentList* agent_list_create(int initial_capacity);
void       agent_list_free(AgentList* list);
void       agent_list_add(AgentList* list, Agent* a);

// Lifecycle
void agent_die(Agent* agent);

// Movement & step
void agent_move(Agent* agent, int direction); // -1 left, +1 right
void agent_step(Agent* agent, int (*rng)(int min, int max)); // rng may be NULL for default
void agent_step_non_random(Agent* agent, AgentList* agentList);

// Utilities
void agent_set_location_of_all(AgentList* agentList, CellList* cellList, int index);

#endif