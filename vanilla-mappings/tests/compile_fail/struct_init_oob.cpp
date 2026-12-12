#include "Data/VanillaData.h"

int main() {
    RailStates s{ .rail_direction = 10 };
    return s.rail_direction.value();
}
