#include "Types/IntRange.hpp"

int main() {
    int v = 5;
    IntRange<0, 9> x = v;
    return x.value();
}
