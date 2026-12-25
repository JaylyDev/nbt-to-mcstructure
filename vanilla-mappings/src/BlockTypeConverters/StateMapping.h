#pragma once

#include <string>
#include "Types/IntRange.h"

// Java `facing` to Bedrock direction numbers shared by many converters.
// Unknown values map to 0, matching the zero-initialised state they replace.

// north 2, south 3, west 4, east 5.
inline IntRange<0, 5> horizontalFacingDirection(const std::string& facing) {
    if (facing == "north") return 2;
    if (facing == "south") return 3;
    if (facing == "west") return 4;
    if (facing == "east") return 5;
    return 0;
}

// down 0, up 1, then the horizontal values above.
inline IntRange<0, 5> facingDirection(const std::string& facing) {
    if (facing == "up") return 1;
    return horizontalFacingDirection(facing);
}

// south 0, west 1, north 2, east 3.
inline IntRange<0, 3> southWestNorthEastDirection(const std::string& facing) {
    if (facing == "west") return 1;
    if (facing == "north") return 2;
    if (facing == "east") return 3;
    return 0;
}