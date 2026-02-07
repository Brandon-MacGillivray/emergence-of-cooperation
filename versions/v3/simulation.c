#include "simulation.h"
#include "misc_tools.h"
#include <stdlib.h>

void sim_init(Simulation* sim, int numAgents, int numInnerCells) {
    sim->cells = cell_list_create(8);
    initCells(sim->cells, numInnerCells);

    sim->agents = agent_list_create(numAgents);
    // create agents at first inner cell (index 1)
    for (int i = 0; i < numAgents; ++i) {
        Agent* a = agent_create(i, NULL); // temp
        agent_list_add(sim->agents, a);
    }
    // place agents to first inner cell index 1 (after water)
    agent_set_location_of_all(sim->agents, sim->cells, 1);
    // ensure global lastID reflects the last assigned ID
    lastID = numAgents - 1;
    sim->cycle = 0;
}

void sim_step(Simulation* sim) {
    // Snapshot size to avoid iterating over newly added agents in this cycle
    int original_count = sim->agents->size;
    for (int i = 0; i < original_count; ++i) {
        // agent_step(sim->agents->list[i], NULL);
		agent_step_non_random(sim->agents->list[i], sim->agents);
    }
    // Update fire dynamics after agents act
    cell_fire_step(sim->cells);
    sim->cycle += 1;
}

void sim_free(Simulation* sim) {
    if (!sim) return;
    if (sim->agents) agent_list_free(sim->agents);
    if (sim->cells) cell_list_free(sim->cells);
}
