#include "BlockTypeConverters/Signs.h"

#include <unordered_map>
#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockCeilingHangingSignProperties = AcaciaHangingSignStates;
using BedrockWallHangingSignProperties = OakHangingSignStates;
using BedrockWallSignProperties = WallSignStates;
using BedrockStandingSignProperties = StandingSignStates;

namespace {
const std::unordered_map<std::string, std::string>& getWallSignsMap() {
    static const std::unordered_map<std::string, std::string> kMap = {
        {"minecraft:dark_oak_wall_sign", "minecraft:darkoak_wall_sign"},
        {"minecraft:oak_wall_sign", "minecraft:wall_sign"},
    };
    return kMap;
}

const std::unordered_map<std::string, std::string>& getStandingSignsMap() {
    static const std::unordered_map<std::string, std::string> kMap = {
        {"minecraft:dark_oak_sign", "minecraft:darkoak_standing_sign"},
        {"minecraft:oak_sign", "minecraft:standing_sign"},
    };
    return kMap;
}
}  // namespace

JavaCeilingHangingSignProperties JavaCeilingHangingSignProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "attached", "false"),
        getProp(props, "rotation", "0"),
        getProp(props, "waterlogged", "false"),
    };
}

JavaWallSignProperties JavaWallSignProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing", "north"),
        getProp(props, "waterlogged", "false"),
    };
}

JavaStandingSignProperties JavaStandingSignProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "rotation", "0"),
        getProp(props, "waterlogged", "false"),
    };
}

JavaWallHangingSignProperties JavaWallHangingSignProperties::fromMap(const JavaPropertiesMap& props) {
    return {JavaWallSignProperties::fromMap(props)};
}

BedrockBlock CeilingHangingSignTypeConverter::convertTyped(const std::string& id, const JavaCeilingHangingSignProperties& properties) const {
    BedrockCeilingHangingSignProperties states{};
    states.attached_bit = (properties.attached == "true");

    if (properties.rotation == "0") {
        states.facing_direction = 3;
    } else if (properties.rotation == "4") {
        states.facing_direction = 4;
    } else if (properties.rotation == "12") {
        states.facing_direction = 5;
    } else {
        states.facing_direction = 2;
    }

    states.ground_sign_direction = parseIntRange<0, 15>(properties.rotation);
    states.hanging = true;
    return toBedrockBlock(id, states);
}

BedrockBlock CeilingHangingSignTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCeilingHangingSignProperties::fromMap(properties));
}

BedrockBlock WallHangingSignTypeConverter::convertTyped(const std::string& id, const JavaWallHangingSignProperties& properties) const {
    BedrockWallHangingSignProperties states{};
    states.attached_bit = true;
    states.hanging = false;

    if (properties.facing == "north") {
        states.facing_direction = 2;
        states.ground_sign_direction = 8;
    } else if (properties.facing == "south") {
        states.facing_direction = 3;
        states.ground_sign_direction = 0;
    } else if (properties.facing == "west") {
        states.facing_direction = 4;
        states.ground_sign_direction = 4;
    } else if (properties.facing == "east") {
        states.facing_direction = 5;
        states.ground_sign_direction = 12;
    }

    std::string bedrockId = id;
    if (auto pos = bedrockId.find("_wall"); pos != std::string::npos) {
        bedrockId.erase(pos, 5);
    }
    return toBedrockBlock(bedrockId, states);
}

BedrockBlock WallHangingSignTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWallHangingSignProperties::fromMap(properties));
}

BedrockBlock WallSignTypeConverter::convertTyped(const std::string& id, const JavaWallSignProperties& properties) const {
    BedrockWallSignProperties states{};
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

    const auto& map = getWallSignsMap();
    const auto it = map.find(id);
    return toBedrockBlock(it != map.end() ? it->second : id, states);
}

BedrockBlock WallSignTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaWallSignProperties::fromMap(properties));
}

BedrockBlock StandingSignTypeConverter::convertTyped(const std::string& id, const JavaStandingSignProperties& properties) const {
    BedrockStandingSignProperties states{};
    states.ground_sign_direction = parseIntRange<0, 15>(properties.rotation);

    const auto& map = getStandingSignsMap();
    if (auto it = map.find(id); it != map.end()) {
        return toBedrockBlock(it->second, states);
    }

    std::string bedrockId = id;
    if (auto pos = bedrockId.find("_sign"); pos != std::string::npos) {
        bedrockId.replace(pos, 5, "_standing_sign");
    }
    return toBedrockBlock(bedrockId, states);
}

BedrockBlock StandingSignTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaStandingSignProperties::fromMap(properties));
}
