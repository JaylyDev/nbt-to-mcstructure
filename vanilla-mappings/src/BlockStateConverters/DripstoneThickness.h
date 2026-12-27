#pragma once

#include <string>

// Converts Java `thickness` to the Bedrock `dripstone_thickness` state.
class DripstoneThicknessStateConverter {
public:
    static std::string fromThickness(const std::string& thickness) {
        if (thickness == "tip_merge") return "merge";
        if (thickness.empty()) return "tip";
        return thickness;
    }
};
