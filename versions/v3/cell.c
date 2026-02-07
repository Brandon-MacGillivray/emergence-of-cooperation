#include "cell.h"
#include "constants.h"
#include <string.h>
#include "misc_tools.h"

// internal: AgentList helpers used only for cell occupancy
static AgentList* agentlist_create_internal(int initial_capacity) {
    AgentList* l = (AgentList*)malloc(sizeof(AgentList));
    l->capacity = initial_capacity > 0 ? initial_capacity : 8;
    l->size = 0;
    l->list = (Agent**)malloc(sizeof(Agent*) * l->capacity);
    return l;
}

static void agentlist_free_internal(AgentList* l) {
    if (!l) return;
    free(l->list);
    free(l);
}

static void agentlist_add_internal(AgentList* l, Agent* a) {
    if (l->size >= l->capacity) {
        l->capacity *= 2;
        l->list = (Agent**)realloc(l->list, sizeof(Agent*) * l->capacity);
    }
    l->list[l->size++] = a;
}

static void agentlist_remove_internal(AgentList* l, Agent* a) {
    if (!l || l->size == 0) return;
    for (int i = 0; i < l->size; ++i) {
        if (l->list[i] == a) {
            // swap with last
            l->list[i] = l->list[l->size - 1];
            l->size--;
            return;
        }
    }
}

// public:

Cell* cell_create(int numBuckets, int fire, int cellIndex) {
    Cell* tempCell = (Cell*)malloc(sizeof(Cell));
    tempCell->numBuckets = numBuckets;
    tempCell->fire = fire;
    tempCell->currentAgents = NULL;
    tempCell->cellIndex = cellIndex;
    tempCell->pLeftCell = NULL;
    tempCell->pRightCell = NULL;
	tempCell->bucketPlacedCount = 0;
	tempCell->bucketPickedupCount = 0;
    return tempCell;
}

void cell_destroy(Cell* c) {
    if (!c) return;
    if (c->currentAgents) agentlist_free_internal(c->currentAgents);
    free(c);
}

CellList* cell_list_create(int initial_capacity) {
    CellList* list = (CellList*)malloc(sizeof(CellList));
    list->capacity = initial_capacity > 0 ? initial_capacity : 8;
    list->size = 0;
    list->list = (Cell**)malloc(sizeof(Cell*) * list->capacity);
    return list;
}

void cell_list_free(CellList* list) {
    if (!list) return;
    for (int i = 0; i < list->size; ++i) {
        cell_destroy(list->list[i]);
    }
    free(list->list);
    free(list);
}

static void addCell(CellList* cellList, Cell* pCell) {
    if (cellList->size >= cellList->capacity) {
        cellList->capacity *= 2;
        Cell** tempList = (Cell**)realloc(cellList->list, cellList->capacity * sizeof(Cell*));
        if (tempList == NULL) {
            fprintf(stderr, "ERROR: Failed to reallocate memory for cell list\n");
            exit(1);
        }
        cellList->list = tempList;
    }
    cellList->list[cellList->size] = pCell;
    cellList->size++;
}

void linkCells(CellList* cellList) {
    for (int i = 0; i < cellList->size; i++) {
        if (i > 0) {
            cellList->list[i]->pLeftCell = cellList->list[i-1];
        }
        if (i < cellList->size - 1) {
            cellList->list[i]->pRightCell = cellList->list[i+1];
        }
    }
}

Cell* cell_neighbor(Cell* c, int dir) {
    if (dir < 0) return c ? c->pLeftCell : NULL;
    if (dir > 0) return c ? c->pRightCell : NULL;
    return c;
}

void cell_agent_enter(Cell* c, Agent* a) {
    if (!c || !a) return;
    if (!c->currentAgents) c->currentAgents = agentlist_create_internal(4);
    agentlist_add_internal(c->currentAgents, a);
    a->currentCell = c;
    a->currentCellIndex = c->cellIndex;
}

void cell_agent_leave(Cell* c, Agent* a) {
    if (!c || !a || !c->currentAgents) return;
    agentlist_remove_internal(c->currentAgents, a);
    a->currentCell = NULL;
    a->currentCellIndex = -1;
}

void cell_transfer_agent(Cell* from, Cell* to, Agent* a) {
    if (!a) return;
    if (from) cell_agent_leave(from, a);
    if (to)   cell_agent_enter(to, a);
}

bool cell_can_enter(Cell* c) {
    // For now, all cells are enterable
    (void)c;
    return true;
}

void cell_on_enter(Cell* c, Agent* a) {
    if (!c || !a) return;
    if (c->fire > 0) {
        // entering fire kills the agent
        a->alive = 0;
        // remove agent from this cell since dead agents do not occupy
        cell_agent_leave(c, a);
    }
}

bool cell_try_take_bucket(Cell* c) {
    if (!c) return false;
    if (c->numBuckets > 0) {
        c->numBuckets -= 1;
		c->bucketPickedupCount++;
        return true;
    }
    return false;
}

bool cell_try_place_bucket(Cell* c) {
	bool rt = false;
	
    if (!c) {
		rt = false;
	}
	else if (c->fire > 0) {
		c->fire -= 1;
		if (c->fire <= 0) {
			c->fire = 0;
		}
		rt = true;
	} else {
		c->numBuckets += 1;
		rt = true;
	}
	
	if (rt) c->bucketPlacedCount++;
	
	return rt;
}

void cell_list_reindex(CellList* list) {
    if (!list) return;
    for (int i = 0; i < list->size; ++i) {
        Cell* c = list->list[i];
        c->cellIndex = i;
        if (c->currentAgents) {
            for (int j = 0; j < c->currentAgents->size; ++j) {
                Agent* a = c->currentAgents->list[j];
                a->currentCellIndex = i;
            }
        }
    }
}

void asCELLemble(CellList* cellList, int numInnerCells) {
    // Create water cell on the left
    addCell(cellList, cell_create(WATER_CELL_BUCKETS_INFINITY, 0, -1));
    // Create inner cells
    for (int i = 0; i < numInnerCells; i++) {
        addCell(cellList, cell_create(0, 0, -1));
    }
    // Create fire cell on the right
    addCell(cellList, cell_create(0, FIRE_CELL_INITIAL, -1));
}

void initCells(CellList* cellList, int numInnerCells) {
    asCELLemble(cellList, numInnerCells);
    linkCells(cellList);
    // allocate agent lists
    for (int i = 0; i < cellList->size; ++i) {
        if (!cellList->list[i]->currentAgents) {
            cellList->list[i]->currentAgents = agentlist_create_internal(4);
        }
    }
    cell_list_reindex(cellList);
}

void cell_fire_step(CellList* cellList) {
    if (!cellList || cellList->size == 0) return;
    int n = cellList->size;
    int* ignite = (int*)calloc(n, sizeof(int));
    if (!ignite) return;

    // Snapshot spread from currently burning cells only
    for (int i = 0; i < n; ++i) {
        Cell* c = cellList->list[i];
        if (c->fire > 0) {
            // growth
            if (c->fire < FIRE_MAX) {
                int add = FIRE_GROWTH_PER_STEP;
                long next = (long)c->fire + add;
                c->fire = (int)(next > FIRE_MAX ? FIRE_MAX : next);
            }
			if (c->fire == FIRE_MAX) {
				if (c->pLeftCell) {
					ignite[i - 1 >= 0 ? i - 1 : 0] = 1;
            }
				if (c->pRightCell) {
					ignite[i + 1 < n ? i + 1 : n - 1] = 1;
				}
			}
        }
    }

    // Apply ignition
    for (int i = 0; i < n; ++i) {
        if (ignite[i]) {
            Cell* c = cellList->list[i];
            if (c->fire < FIRE_NEW_CELL_INITIAL) {
				c->fire = FIRE_NEW_CELL_INITIAL;
				// kill all agents currently on cell
				for (int k = 0; k < c->currentAgents->size; k++) {
					agent_die(c->currentAgents->list[k]);
				}
			}
        }
    }

    free(ignite);
}
