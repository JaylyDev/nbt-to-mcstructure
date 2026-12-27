#pragma once

#include <string>
#include "Types/IntRange.h"

// Converts Java `facing` to the Bedrock `weirdo_direction` state.
class WeirdoDirectionStateConverter {
public:
    static IntRange<0, 3> fromFacing(const std::string& facing) {
        if (facing == "west") return 1;
        if (facing == "south") return 2;
        if (facing == "north") return 3;
        return 0;
    }
};
