#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"
#include "Types/IntRange.hpp"

struct JavaTwistingVinesProperties {
    std::string age;

    static JavaTwistingVinesProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .age = getProp(props, "age"),
        };
    }
};

using BedrockTwistingVinesProperties = TwistingVinesStates;

class TwistingVinesTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTwistingVinesProperties& properties) const {
        BedrockTwistingVinesProperties states{};
        if (id == "minecraft:twisting_vines_plant") {
            states.twisting_vines_age = 0;
            return toBedrockBlock("minecraft:twisting_vines", states);
        }

        states.twisting_vines_age = properties.age.empty() ? IntRange<0, 25>(0) : parseIntRange<0, 25>(properties.age);
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaTwistingVinesProperties::fromMap(properties));
    }
};
