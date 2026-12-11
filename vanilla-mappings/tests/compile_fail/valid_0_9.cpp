#include "Types/IntRange.hpp"

int main() {
    IntRange<0, 9> a = 0;
    IntRange<0, 9> b = 9;
    return a.value() + b.value() - 9;
}
