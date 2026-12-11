#include "Types/IntRange.h"

int main() {
    IntRange<0, 9> x = 0;
    x = 10;
    return x.value();
}
