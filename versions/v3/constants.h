#ifndef CONSTANTS_H
#define CONSTANTS_H

#define WATER_CELL_BUCKETS_INFINITY 2000000000
#define FIRE_CELL_INITIAL 100
#define FIRE_NEW_CELL_INITIAL 1
#define FIRE_GROWTH_PER_STEP 1      // fire intensity increase per cycle in burning cells
#define FIRE_SPREAD_CHANCE_PERCENT 1 // 0-100 chance per neighbor per cycle
#define FIRE_MAX 100             // cap to avoid overflow
#define INPUT_LENGTH 12
#define OUTPUT_LENGTH 4
#define ACTION_MAP_LENGTH 4096 // 2 ** INPUT_LENGTH

// Safety cap to prevent runaway growth during simulation
#define MAX_AGENTS 1000

#endif
