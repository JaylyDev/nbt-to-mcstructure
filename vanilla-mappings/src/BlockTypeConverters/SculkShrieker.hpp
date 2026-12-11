#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaSculkShriekerProperties {
    std::string can_summon;
    std::string shrieking;
    std::string waterlogged;

    static JavaSculkShriekerProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "can_summon"),
            getProp(props, "shrieking"),
            getProp(props, "waterlogged"),
        };
    }
};

using BedrockSculkShriekerProperties = SculkShriekerStates;

class SculkShriekerTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaSculkShriekerProperties& /*properties*/) const {
        BedrockSculkShriekerProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaSculkShriekerProperties::fromMap(properties));
    }
};
