#include "BlockTypeConverters/Pumpkin.h"

#include "Data/VanillaData.h"

using BedrockPumpkinProperties = PumpkinStates;
using BedrockJackOLanternProperties = PumpkinStates;

JavaPumpkinProperties JavaPumpkinProperties::fromMap(const JavaPropertiesMap& /*props*/) {
    return {};
}

JavaJackOLanternProperties JavaJackOLanternProperties::fromMap(const JavaPropertiesMap& props) {
    return {getProp(props, "facing", "north")};
}

BedrockBlock PumpkinTypeConverter::convertTyped(const std::string& id, const JavaPumpkinProperties& /*properties*/) const {
    BedrockPumpkinProperties states{};
    states.minecraft_cardinal_direction = "north";
    return toBedrockBlock(id, states);
}

BedrockBlock PumpkinTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaPumpkinProperties::fromMap(properties));
}

BedrockBlock JackOLanternTypeConverter::convertTyped(const std::string& id, const JavaJackOLanternProperties& properties) const {
    BedrockJackOLanternProperties states{};
    states.minecraft_cardinal_direction = properties.facing;
    if (id == "minecraft:jack_o_lantern") {
        return toBedrockBlock("minecraft:lit_pumpkin", states);
    }
    return toBedrockBlock(id, states);
}

BedrockBlock JackOLanternTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaJackOLanternProperties::fromMap(properties));
}
