#include "Types/IntRange.h"

int main() {
    int v = 5;
    IntRange<0, 9> x = v;
    return x.value();
}
