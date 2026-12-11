#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaTripWireHookProperties {
    std::string attached;
    std::string facing;
    std::string powered;

    static JavaTripWireHookProperties fromMap(const JavaPropertiesMap& props);
};

class TripWireHookTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTripWireHookProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
