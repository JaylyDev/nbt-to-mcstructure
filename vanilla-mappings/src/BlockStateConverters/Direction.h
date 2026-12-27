#pragma once

#include <string>
#include "Types/IntRange.h"

// Converts Java `facing` to the Bedrock `direction` state.
class DirectionStateConverter {
public:
    static IntRange<0, 3> fromSouthWestNorthEast(const std::string& facing) {
        if (facing == "west") return 1;
        if (facing == "north") return 2;
        if (facing == "east") return 3;
        return 0;
    }

    static IntRange<0, 3> fromNorthEastSouthWest(const std::string& facing) {
        if (facing == "east") return 1;
        if (facing == "south") return 2;
        if (facing == "west") return 3;
        return 0;
    }

    static IntRange<0, 3> fromEastWestSouthNorth(const std::string& facing) {
        if (facing == "west") return 1;
        if (facing == "south") return 2;
        if (facing == "north") return 3;
        return 0;
    }
};
