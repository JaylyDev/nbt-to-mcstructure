#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaInfestedRotatedPillarProperties {
    std::string axis;

    static JavaInfestedRotatedPillarProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "axis"),
        };
    }
};

using BedrockInfestedRotatedPillarProperties = InfestedDeepslateStates;

class InfestedRotatedPillarTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaInfestedRotatedPillarProperties& /*properties*/) const {
        BedrockInfestedRotatedPillarProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaInfestedRotatedPillarProperties::fromMap(properties));
    }
};
