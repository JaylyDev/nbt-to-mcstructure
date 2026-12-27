#pragma once

#include <string>
#include "Types/IntRange.h"

// Converts Java `facing` to the Bedrock `facing_direction` state.
class FacingDirectionStateConverter {
public:
    static IntRange<0, 5> fromHorizontalFacing(const std::string& facing) {
        if (facing == "north") return 2;
        if (facing == "south") return 3;
        if (facing == "west") return 4;
        if (facing == "east") return 5;
        return 0;
    }

    static IntRange<0, 5> fromFacing(const std::string& facing) {
        if (facing == "up") return 1;
        return fromHorizontalFacing(facing);
    }
};
