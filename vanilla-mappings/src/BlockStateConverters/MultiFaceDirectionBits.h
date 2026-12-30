#pragma once

#include <string>
#include "Types/IntRange.h"

// Converts Java directional face booleans to the Bedrock `multi_face_direction_bits` state.
class MultiFaceDirectionBitsStateConverter {
public:
    static IntRange<0, 63> fromFaces(
        const std::string& east,
        const std::string& north,
        const std::string& west,
        const std::string& south,
        const std::string& up,
        const std::string& down
    ) {
        int bits = 0;
        if (east == "true") bits += 32;
        if (north == "true") bits += 16;
        if (west == "true") bits += 8;
        if (south == "true") bits += 4;
        if (up == "true") bits += 2;
        if (down == "true") bits += 1;
        return IntRange<0, 63>::fromRuntime(bits);
    }
};
