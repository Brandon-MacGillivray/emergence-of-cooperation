#include "misc_tools.h"

int returnRandom(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int countDigits(int num) {
    int count = 0;
    if (num == 0) return 1;
    if (num < 0) {
        count++;
        num = -num;
    }
    while (num > 0) {
        num /= 10;
        count++;
    }
    return count;
}

int binToInt(int* bits, int size) {
	int value = 0;
	for (int i = 0; i < size; i++) {
		value = (value << 1) | bits[i];
	}
	return value;
}