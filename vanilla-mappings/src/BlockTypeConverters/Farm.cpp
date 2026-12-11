#include "BlockTypeConverters/Farm.h"

#include "Data/VanillaData.h"

using BedrockFarmProperties = FarmlandStates;

JavaFarmProperties JavaFarmProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "moisture", "0"),
    };
}

BedrockBlock FarmTypeConverter::convertTyped(const std::string& id, const JavaFarmProperties& /*properties*/) const {
    BedrockFarmProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock FarmTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaFarmProperties::fromMap(properties));
}
