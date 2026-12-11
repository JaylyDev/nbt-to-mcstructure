#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaTestBlockProperties {
    std::string mode;

    static JavaTestBlockProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .mode = getProp(props, "mode"),
        };
    }
};

using BedrockTestBlockProperties = EmptyStates;

class TestBlockTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTestBlockProperties& /*properties*/) const {
        BedrockTestBlockProperties state{};
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaTestBlockProperties::fromMap(properties));
    }
};
