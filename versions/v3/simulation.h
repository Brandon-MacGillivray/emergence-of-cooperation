#ifndef SIMULATION_H
#define SIMULATION_H

#include "structs.h"
#include "agent.h"
#include "cell.h"

typedef struct Simulation {
    AgentList* agents;
    CellList* cells;
    int cycle;
} Simulation;

void sim_init(Simulation* sim, int numAgents, int numInnerCells);
void sim_step(Simulation* sim);
void sim_free(Simulation* sim);

#endif