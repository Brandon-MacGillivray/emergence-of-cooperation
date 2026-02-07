#include "agent.h"
#include "cell.h"
#include "constants.h"

int lastID = 0;

void agent_set_action_values_random(struct InputActionMap* map) {
	for (int i = 0; i < ACTION_MAP_LENGTH; i++) {		
		map->actions[i].bits[0] = returnRandom(0,2);
		map->actions[i].bits[1] = returnRandom(0,2);
		map->actions[i].bits[2] = returnRandom(0,2);
		map->actions[i].bits[3] = returnRandom(0,1);
	}
}

Agent* agent_create(int id, Cell* currentCell) {
    Agent* a = (Agent*)malloc(sizeof(Agent));
    a->ID = id;
    a->alive = 1;
    a->hasWater = 0;
    a->currentCell = currentCell;
    a->currentCellIndex = currentCell ? currentCell->cellIndex : -1;
    if (currentCell) {
        cell_agent_enter(currentCell, a);
    }
	agent_set_action_values_random(&a->map);
	a->mate = 0;
	
    return a;
}

void agent_destroy(Agent* a) {
    if (!a) return;
    // agent is owned by global list; cells only reference, so just free
    free(a);
}

AgentList* agent_list_create(int initial_capacity) {
    AgentList* l = (AgentList*)malloc(sizeof(AgentList));
    l->capacity = initial_capacity > 0 ? initial_capacity : 8;
    l->size = 0;
    l->list = (Agent**)malloc(sizeof(Agent*) * l->capacity);
    return l;
}

void agent_list_free(AgentList* list) {
    if (!list) return;
    for (int i = 0; i < list->size; ++i) {
        agent_destroy(list->list[i]);
    }
    free(list->list);
    free(list);
}

void agent_list_add(AgentList* list, Agent* a) {
    if (list->size >= list->capacity) {
        list->capacity *= 2;
        list->list = (Agent**)realloc(list->list, sizeof(Agent*) * list->capacity);
    }
    list->list[list->size++] = a;
}

void agent_die(Agent* agent) {
    if (!agent || agent->alive == 0) return;
    Cell* c = agent->currentCell;
    if (c) {
        cell_agent_leave(c, agent);
    }
    agent->alive = 0;
}

void agent_move(Agent* agent, int direction) {
    if (!agent || agent->alive == 0) return;
    if (!agent->currentCell) return;

    Cell* from = agent->currentCell;
    Cell* to = cell_neighbor(from, direction);
    if (!to) return;
    if (!cell_can_enter(to)) return;

    cell_transfer_agent(from, to, agent);
    // apply terrain rule on entering destination
    cell_on_enter(to, agent);
}

static void agent_pickup_bucket(Agent* agent, int dir) {
    if (!agent || agent->alive == 0) return;
    Cell* target = cell_neighbor(agent->currentCell, dir);
    if (!target) return;
    if (!agent->hasWater) {
        if (cell_try_take_bucket(target)) {
            agent->hasWater = 1;
        }
    }
}

static void agent_place_bucket(Agent* agent, int dir) {
    if (!agent || agent->alive == 0) return;
    Cell* target = cell_neighbor(agent->currentCell, dir);
    if (!target) return;
    if (agent->hasWater) {
        if (cell_try_place_bucket(target)) {
            agent->hasWater = 0;
        }
    }
}

int agent_search_mate(Cell* cell, int minCount) {
	int count = 0;
    if (!cell || !cell->currentAgents) return 0;
    for (int i = 0; i < cell->currentAgents->size; i++) {
        Agent* a = cell->currentAgents->list[i];
        if (a && a->mate == 1) count++;
		if (count >= minCount) return 1;
    }
    return 0;
}

void agent_generate_sensory_input(Agent* agent, int* input_bits) {
    if (!agent || !agent->currentCell || !input_bits) return;

    Cell* here  = agent->currentCell;
    Cell* left  = here->pLeftCell;
    Cell* right = here->pRightCell;

    // agent left / here / right
    if (left  && left->currentAgents  && left->currentAgents->size  > 0) input_bits[0] = 1;
    if (here  && here->currentAgents  && here->currentAgents->size  > 0) input_bits[1] = 1;
    if (right && right->currentAgents && right->currentAgents->size > 0) input_bits[2] = 1;

    // bucket left / here / right
    if (left  && left->numBuckets  > 0) input_bits[3] = 1;
    if (here  && here->numBuckets  > 0) input_bits[4] = 1;
    if (right && right->numBuckets > 0) input_bits[5] = 1;

    // fire left / here / right
    if (left  && left->fire  > 0) input_bits[6] = 1;
    if (here  && here->fire  > 0) input_bits[7] = 1;
    if (right && right->fire > 0) input_bits[8] = 1;
	
	// exist mate on left cell?
	input_bits[9] = agent_search_mate(agent->currentCell->pLeftCell, 1);
	
	// exist mate here?
	if (agent->mate == 1) {
		input_bits[10] = agent_search_mate(agent->currentCell, 2);
	} else {
		input_bits[10] = agent_search_mate(agent->currentCell, 1);
	}
	
	// exist mate on right cell?
	input_bits[11] = agent_search_mate(agent->currentCell->pRightCell, 1);
	 
}

void agent_step(Agent* agent, int (*rng)(int min, int max)) {
    if (!agent || agent->alive == 0) return;
    if (!rng) rng = returnRandom;

    // Random bucket action:
    int action = rng(0, 2); // 0: none, 1: pickup, 2: place
    int dir = rng(-1, 1);   // -1 left, 0 here, +1 right

    if (action == 1) agent_pickup_bucket(agent, dir);
    if (action == 2) agent_place_bucket(agent, dir);

    // Random movement: -1 or +1
    int mv = rng(0, 1) == 0 ? -1 : +1;
    agent_move(agent, mv);
}

struct OutputBinaryNumber agent_get_action_string(Agent* agent, int input) {
	return agent->map.actions[input];	
}

void agent_take_action(Agent* agent, OutputBinaryNumber action) {
	// movement
	switch (action.bits[0]) {
		case 0: // stay here
			break;
		case 1: // go left
			agent_move(agent, -1);
			break;
		case 2: // go right
			agent_move(agent, 1);
			break;
	}

	// placement
	switch (action.bits[1]) {
		case 0: // place here
			agent_place_bucket(agent, 0);
			break;;
		case 1: // place left
			agent_place_bucket(agent, -1);
			break;
		case 2: // place right
			agent_place_bucket(agent, 1);
			break;
	}
	
	// pickup
	switch (action.bits[2]) {
		case 0: // pickup here
			agent_pickup_bucket(agent, 0);
			break;
		case 1: // pickup left
			agent_pickup_bucket(agent, -1);
			break;
		case 2: // pickup right
			agent_pickup_bucket(agent, 1);
			break;
	}
	
	// mating
	switch (action.bits[3]) {
		case 0: // no mate
			agent->mate = 0;
			break;
		case 1: // mate
			agent->mate = 1;
			break;
	}
}

Agent* agent_find_mate_in_cell(Cell* cell, Agent* thisAgent) {
    if (!cell || !cell->currentAgents) return NULL;
    for (int i = 0; i < cell->currentAgents->size; i++) {
        Agent* cand = cell->currentAgents->list[i];
        if (!cand || cand == thisAgent) continue;
        if (cand->mate == 1) {
            return cand;
        }
    }
    return NULL;
}

Agent* crossover(int crossoverPoint, Agent* thisAgent, Agent* mate) {
	Agent* newAgent = agent_create(++lastID, thisAgent->currentCell);
	for (int i = 0; i < crossoverPoint; i++) {
		newAgent->map.actions[i] = thisAgent->map.actions[i];
	}
	for (int i = crossoverPoint; i < ACTION_MAP_LENGTH; i++) {
		newAgent->map.actions[i] = mate->map.actions[i];
	}
	return newAgent;
}  

void agent_step_non_random(Agent* agent, AgentList* agentList) {
	if (!agent || agent->alive == 0) return;
	int input_bits[INPUT_LENGTH] = {0,0,0,0,0,0,0,0,0,0,0,0}; // too hardcoded
	
	agent_generate_sensory_input(agent, input_bits);
	
	int actionMappingIndex = binToInt(input_bits, INPUT_LENGTH);
	
	// get the action string
	OutputBinaryNumber action = agent_get_action_string(agent, actionMappingIndex);

	// use the action string to take action
	agent_take_action(agent, action);
	
	if (agent->mate == 1 && agent->currentCell) {
		Agent* mate = agent_find_mate_in_cell(agent->currentCell, agent);
		if (mate != NULL) {
			// Respect global cap to avoid runaway growth
			if (agentList->size < MAX_AGENTS) {
				int crossoverPoint = returnRandom(0, ACTION_MAP_LENGTH-1);
				Agent* newAgent = crossover(crossoverPoint, agent, mate);
				// TODO: mutation could be applied here to newAgent->map
				agent_list_add(agentList, newAgent);
			}
		}
		
	}
}

void agent_set_location_of_all(AgentList* agentList, CellList* cellList, int index) {
    if (!agentList || !cellList) return;
    if (index < 0 || index >= cellList->size) return;
    Cell* c = cellList->list[index];
    for (int i = 0; i < agentList->size; i++) {
        cell_agent_enter(c, agentList->list[i]);
    }
}
