#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include "misc_tools.h"
#include "csv_utils.h"
#include "agent.h"
#include "cell.h"
#include "simulation.h"

int main(void) {
    srand((unsigned int)time(NULL));

    // Parameters
    int numAgents = 50;
    int numInnerCells = 10; // between water and fire
    int numCycles = 2000;

    // Output files
    const char* per_cycle_filename = "num_agents.csv";
    const char* agent_snapshot = "agents_state.csv";
    const char* cell_snapshot  = "cells_state.csv";
    const char* meta_snapshot  = "metadata.csv";
    const char* fire_cycle_filename = "fire_level.csv";
    const char* buckets_cycle_filename = "num_buckets.csv";
	const char* placed_bucket_actions = "placed_bucket_actions.csv";
	const char* picked_bucket_actions = "picked_bucket_actions.csv";

    // init empty per-cycle csv
    csv_write(per_cycle_filename);
    csv_write(fire_cycle_filename);
    csv_write(buckets_cycle_filename);
	csv_write(placed_bucket_actions);
	csv_write(picked_bucket_actions);

    Simulation sim;
    sim_init(&sim, numAgents, numInnerCells);

    for (int j = 0; j < numCycles; ++j) {
        sim_step(&sim);
        saveCellState(per_cycle_filename, sim.cells);
        saveFireState(fire_cycle_filename, sim.cells);
        saveBucketState(buckets_cycle_filename, sim.cells);
		savePlaceBucketActions(placed_bucket_actions, sim.cells);
		savePickedBucketActions(picked_bucket_actions, sim.cells);
    }

    // finalize and write snapshots
    cell_list_reindex(sim.cells);
    csv_save_global_agent_state(agent_snapshot, sim.agents);
    csv_save_global_cell_state(cell_snapshot, sim.cells);
    csv_save_global_metadata(meta_snapshot, sim.cycle);
	csv_save_agent_action_maps("agent_maps.csv", sim.agents);

    sim_free(&sim);

    printf("Simulation complete. Wrote %s, %s, %s, %s, %s, %s\n",
           per_cycle_filename, fire_cycle_filename, buckets_cycle_filename,
           agent_snapshot, cell_snapshot, meta_snapshot);

    return 0;
}
