#include "BlockTypeConverters/SugarCane.h"

#include "Data/VanillaData.h"
#include "Types/IntRange.h"

using BedrockSugarCaneProperties = ReedsStates;

JavaSugarCaneProperties JavaSugarCaneProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "age"),
    };
}

BedrockBlock SugarCaneTypeConverter::convertTyped(const std::string& /*id*/, const JavaSugarCaneProperties& properties) const {
    BedrockSugarCaneProperties state{};
    state.age = properties.age.empty() ? IntRange<0, 15>{0} : parseIntRange<0, 15>(properties.age);
    return toBedrockBlock("minecraft:reeds", state);
}

BedrockBlock SugarCaneTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSugarCaneProperties::fromMap(properties));
}
