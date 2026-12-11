#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaMossyCarpetProperties {
    std::string bottom;
    std::string east;
    std::string north;
    std::string south;
    std::string west;

    static JavaMossyCarpetProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "bottom"),
            getProp(props, "east"),
            getProp(props, "north"),
            getProp(props, "south"),
            getProp(props, "west"),
        };
    }
};

using BedrockMossyCarpetProperties = PaleMossCarpetStates;

class MossyCarpetTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaMossyCarpetProperties& /*properties*/) const {
        BedrockMossyCarpetProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaMossyCarpetProperties::fromMap(properties));
    }
};
