#pragma once

#include <string>
#include "Types/IntRange.h"

// Converts Java `sculk_sensor_phase` to the Bedrock `sculk_sensor_phase` state.
class SculkSensorPhaseStateConverter {
public:
    static IntRange<0, 2> fromPhase(const std::string& phase) {
        if (phase == "active") return 1;
        if (phase == "cooldown") return 2;
        return 0;
    }
};
