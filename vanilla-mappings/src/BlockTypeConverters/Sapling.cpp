#include "BlockTypeConverters/Sapling.h"

#include "Data/VanillaData.h"

using BedrockSaplingProperties = OakSaplingStates;
using BedrockBambooSaplingProperties = BambooSaplingStates;

JavaSaplingProperties JavaSaplingProperties::fromMap(const JavaPropertiesMap& props) {
    return {getProp(props, "stage", "0")};
}

JavaBambooSaplingProperties JavaBambooSaplingProperties::fromMap(const JavaPropertiesMap& /*props*/) {
    return {};
}

BedrockBlock SaplingTypeConverter::convertTyped(const std::string& id, const JavaSaplingProperties& properties) const {
    BedrockSaplingProperties states{};
    states.age_bit = (properties.stage == "1");
    return toBedrockBlock(id, states);
}

BedrockBlock SaplingTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSaplingProperties::fromMap(properties));
}

BedrockBlock BambooSaplingTypeConverter::convertTyped(const std::string& id, const JavaBambooSaplingProperties& /*properties*/) const {
    BedrockBambooSaplingProperties states{};
    states.age_bit = false;
    return toBedrockBlock(id, states);
}

BedrockBlock BambooSaplingTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaBambooSaplingProperties::fromMap(properties));
}
