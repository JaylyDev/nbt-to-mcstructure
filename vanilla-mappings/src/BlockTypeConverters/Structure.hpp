#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaStructureProperties {
    std::string mode;

    static JavaStructureProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "mode"),
        };
    }
};

using BedrockStructureProperties = StructureBlockStates;

class StructureTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaStructureProperties& /*properties*/) const {
        BedrockStructureProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaStructureProperties::fromMap(properties));
    }
};
