#include "misc_tools.h"

int returnRandom(int min, int max) {
    return rand() % (max - min + 1) + min;
}
