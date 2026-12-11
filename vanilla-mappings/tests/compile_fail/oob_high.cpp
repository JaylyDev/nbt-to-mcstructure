#include "Types/IntRange.hpp"

int main() {
    IntRange<0, 9> x = 10;
    return x.value();
}
