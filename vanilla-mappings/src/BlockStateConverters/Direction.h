#pragma once

#include <string>
#include "Types/IntRange.h"

// Java `facing` to the Bedrock `direction` state: south 0, west 1, north 2, east 3. Unknown values map to 0.
inline IntRange<0, 3> southWestNorthEastDirection(const std::string& facing) {
    if (facing == "west") return 1;
    if (facing == "north") return 2;
    if (facing == "east") return 3;
    return 0;
}
