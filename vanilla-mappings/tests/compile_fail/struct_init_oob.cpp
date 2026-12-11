#include "Data/VanillaData.hpp"

int main() {
    RailStates s{ .rail_direction = 10 };
    return s.rail_direction.value();
}
