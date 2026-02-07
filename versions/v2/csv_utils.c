#include "csv_utils.h"
#include "misc_tools.h"

int csv_write(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("error opening file for writing");
        return 1;
    }
    
    // write header and initial rows
    //fprintf(fp, "cycle,agentsAlive,bucketsHeld,bucketsPlaced,fireLevel\n");
    
    fclose(fp);
    return 0;
}

int csv_append(const char* filename, int cycle, int agentsAlive, int bucketsHeld, int bucketsPlaced, int fireLevel) {
    FILE *fp = fopen(filename, "a");
    if (!fp) {
        perror("Error opening file for appending");
        return 1;
    }

    fprintf(fp, "%d,%d,%d,%d,%d\n", cycle, agentsAlive, bucketsHeld, bucketsPlaced, fireLevel);
    fclose(fp);
    return 0;
}

int csv_appendCell(const char* filename, char data) {
    
    FILE *fp = fopen(filename, "a");
    if (!fp) {
        perror("Error opening file for appending");
        return 1;
    }
    
    fprintf(fp, "%c",  data);
    fclose(fp);
    return 0;
}

int csv_read(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Error opening file for reading");
        return 1;
    }

    char line[128];
    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }

    fclose(fp);
    return 0;
}

void saveState(const char* filename, struct CellList* cellList, int currentCycle, int totalCycles) {
    
    int totalAgentsAlive = 0;
    int totalBucketsHeld = 0;
    int totalBucketsPlaced = 0;
    int totalFire = 0;
    
    for (int i = 0; i < cellList->size; i++) {
        struct Cell* cell = cellList->list[i];
        int agentsInCell = cell->currentAgents->size;
        totalAgentsAlive += agentsInCell;
        if (cell->pLeftCell == NULL) { // if water cell
            continue;
        } else {
            totalBucketsPlaced += cell->numBuckets;
        }
        for (int k = 0; k < cell->currentAgents->size; k++) {
            if (cell->currentAgents->list[k]->hasWater == 1) {
                totalBucketsHeld += 1;
            }
        }
        totalFire += cell->fire;
    }
    
    csv_append(filename, currentCycle, totalAgentsAlive, totalBucketsHeld, totalBucketsPlaced, totalFire);
}

void saveCellState(const char* filename, struct CellList* cellList) {
    
    for (int k = 0; k < cellList->size; k++) { 
        
        // the desired variable
        int x = cellList->list[k]->currentAgents->size;
        int charSize = countDigits(x);
        char str[charSize];
        sprintf(str, "%d", x);
        
        for (int i = 0; i < charSize; i++) {
            csv_appendCell(filename, str[i]);
        }
        
        csv_appendCell(filename, ',');
    }
    csv_appendCell(filename, '\n');
}