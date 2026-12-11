#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaSkullProperties {
    static JavaSkullProperties fromMap(const JavaPropertiesMap& /*props*/) {
        return {};
    }
};

struct JavaWallSkullProperties {
    std::string facing;

    static JavaWallSkullProperties fromMap(const JavaPropertiesMap& props) {
        return {getProp(props, "facing", "north")};
    }
};

using BedrockSkullProperties = SkeletonSkullStates;

class SkullTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSkullProperties& /*properties*/) const {
        BedrockSkullProperties states{};
        states.facing_direction = 1;
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaSkullProperties::fromMap(properties));
    }
};

class WallSkullTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWallSkullProperties& properties) const {
        BedrockSkullProperties states{};
        states.facing_direction = 0;

        if (properties.facing == "north") {
            states.facing_direction = 2;
        } else if (properties.facing == "south") {
            states.facing_direction = 3;
        } else if (properties.facing == "west") {
            states.facing_direction = 4;
        } else if (properties.facing == "east") {
            states.facing_direction = 5;
        }

        std::string bedrockId = id;
        if (auto pos = bedrockId.find("_wall"); pos != std::string::npos) {
            bedrockId.erase(pos, 5);
        }
        return toBedrockBlock(bedrockId, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWallSkullProperties::fromMap(properties));
    }
};
