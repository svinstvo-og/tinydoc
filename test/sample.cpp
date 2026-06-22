#include "sample.h"

int Counter::increment(int amount) {
    count += amount;
    return count;
}

void Counter::reset() {
    count = 0;
}
