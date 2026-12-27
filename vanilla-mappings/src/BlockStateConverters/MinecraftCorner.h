#pragma once

#include <string>

// Converts Java stair `shape` to the Bedrock `minecraft:corner` state.
class MinecraftCornerStateConverter {
public:
    static std::string fromShape(const std::string& shape) {
        if (shape == "inner_left" || shape == "inner_right" ||
            shape == "outer_left" || shape == "outer_right") {
            return shape;
        }
        return "none";
    }
};
