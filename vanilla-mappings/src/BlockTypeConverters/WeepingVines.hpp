#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaWeepingVinesProperties {
    std::string age;

    static JavaWeepingVinesProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .age = getProp(props, "age"),
        };
    }
};

using BedrockWeepingVinesProperties = WeepingVinesStates;

class WeepingVinesTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaWeepingVinesProperties& properties) const {
        BedrockWeepingVinesProperties states{};
        if (id == "minecraft:weeping_vines_plant") {
            states.weeping_vines_age = 0;
            return toBedrockBlock("minecraft:weeping_vines", states);
        }

        states.weeping_vines_age = properties.age.empty() ? IntRange<0, 25>(0) : parseIntRange<0, 25>(properties.age);
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaWeepingVinesProperties::fromMap(properties));
    }
};
