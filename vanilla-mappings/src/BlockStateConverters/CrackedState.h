#pragma once

#include <string>

// Converts Java `hatch` to the Bedrock `cracked_state` state.
class CrackedStateConverter {
public:
    static std::string fromHatch(const std::string& hatch) {
        if (hatch == "1") return "cracked";
        if (hatch == "2") return "max_cracked";
        return "no_cracks";
    }
};
