#include "csv_utils.h"
#include "misc_tools.h"
#include <string.h>

int csv_write(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("error opening file for writing");
        return 1;
    }
    fclose(fp);
    return 0;
}

int csv_append(const char* filename, int cycle, int agentsAlive, int bucketsHeld, int bucketsPlaced, int fireLevel) {
    FILE *fp = fopen(filename, "a");
    if (!fp) {
        perror("error opening file for appending");
        return 1;
    }
    fprintf(fp, "%d,%d,%d,%d,%d\n", cycle, agentsAlive, bucketsHeld, bucketsPlaced, fireLevel);
    fclose(fp);
    return 0;
}

int csv_read(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("error opening file for reading");
        return 1;
    }
    fclose(fp);
    return 0;
}

// helper to append a single char to file
static void csv_appendCell(const char* filename, char c) {
    FILE *fp = fopen(filename, "a");
    if (!fp) {
        perror("error opening file for appending");
        return;
    }
    fputc(c, fp);
    fclose(fp);
}

void saveCellState(const char* filename, CellList* cellList) {
    // For each cell, write its currentAgents->size as comma-separated integers on one line
    FILE *fp = fopen(filename, "a");
    if (!fp) {
        perror("error opening file for appending");
        return;
    }
    for (int k = 0; k < cellList->size; k++) {
        int x = cellList->list[k]->currentAgents ? cellList->list[k]->currentAgents->size : 0;
        fprintf(fp, "%d", x);
        if (k < cellList->size - 1) fputc(',', fp);
    }
    fputc('\n', fp);
    fclose(fp);
}

void saveFireState(const char* filename, CellList* cellList) {
    FILE *fp = fopen(filename, "a");
    if (!fp) {
        perror("error opening file for appending");
        return;
    }
    for (int k = 0; k < cellList->size; k++) {
        int fire = cellList->list[k]->fire;
        fprintf(fp, "%d", fire);
        if (k < cellList->size - 1) fputc(',', fp);
    }
    fputc('\n', fp);
    fclose(fp);
}

void saveBucketState(const char* filename, CellList* cellList) {
    FILE *fp = fopen(filename, "a");
    if (!fp) {
        perror("error opening file for appending");
        return;
    }
    for (int k = 0; k < cellList->size; k++) {
        int buckets = cellList->list[k]->numBuckets;
        fprintf(fp, "%d", buckets);
        if (k < cellList->size - 1) fputc(',', fp);
    }
    fputc('\n', fp);
    fclose(fp);
}

void savePlaceBucketActions(const char* filename, CellList* cellList) {
	FILE* fp = fopen(filename, "a");
	if (!fp) {
		perror("error opening file for appending");
		return;
	}
	for (int k = 0; k < cellList->size; k++) {
		int placedBuckets = cellList->list[k]->bucketPlacedCount;
		fprintf(fp, "%d", placedBuckets);
		cellList->list[k]->bucketPlacedCount = 0; // reset count
		if (k < cellList->size - 1) fputc(',',fp);
	}
	fputc('\n',fp);
	fclose(fp);
}

void savePickedBucketActions(const char* filename, CellList* cellList) {
	FILE* fp = fopen(filename, "a");
	if (!fp) {
		perror("error opening file for appending");
		return;
	}
	for (int k = 0; k < cellList->size; k++) {
		int pickedBuckets = cellList->list[k]->bucketPickedupCount;
		fprintf(fp, "%d", pickedBuckets);
		cellList->list[k]->bucketPickedupCount = 0; // reset count
		if (k < cellList->size - 1) fputc(',',fp);
	}
	fputc('\n',fp);
	fclose(fp);
}

void csv_save_global_agent_state(const char* filename, const AgentList* agents) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("error opening file for writing");
        return;
    }
    fprintf(fp, "id,alive,hasWater,currentCellIndex,mate\n");
    for (int i = 0; i < agents->size; ++i) {
        const Agent* a = agents->list[i];
        fprintf(fp, "%d,%d,%d,%d,%d\n", a->ID, a->alive, a->hasWater, a->currentCellIndex, a->mate);
    }
    fclose(fp);
}

void csv_save_global_cell_state(const char* filename, const CellList* cells) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("error opening file for writing");
        return;
    }
    fprintf(fp, "index,numBuckets,fire,agents\n");
    for (int i = 0; i < cells->size; ++i) {
        const Cell* c = cells->list[i];
        fprintf(fp, "%d,%d,%d,%d\n", i, c->numBuckets, c->fire,
                c->currentAgents ? c->currentAgents->size : 0);
    }
    fclose(fp);
}

void csv_save_global_metadata(const char* filename, int last_cycle) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("error opening file for writing");
        return;
    }
    fprintf(fp, "last_cycle,%d\n", last_cycle);
    fclose(fp);
}

void csv_save_agent_action_maps(const char* filename, const AgentList* agents) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("error opening file for writing");
        return;
    }

    // Header row (now includes mating bit)
    fprintf(fp, "agent_id,input_index,move,place,pickup,mate\n");

    for (int i = 0; i < agents->size; ++i) {
        const Agent* a = agents->list[i];
        for (int j = 0; j < ACTION_MAP_LENGTH; ++j) {
            const OutputBinaryNumber action = a->map.actions[j];
            fprintf(fp, "%d,%d,%d,%d,%d,%d\n",
                    a->ID, j,
                    action.bits[0], // movement
                    action.bits[1], // placement
                    action.bits[2], // pickup
                    action.bits[3]  // mate
            );
        }
    }
    fclose(fp);
}
