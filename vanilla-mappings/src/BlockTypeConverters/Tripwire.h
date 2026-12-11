#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaTripwireProperties {
    std::string attached;
    std::string disarmed;
    std::string east;
    std::string north;
    std::string powered;
    std::string south;
    std::string west;

    static JavaTripwireProperties fromMap(const JavaPropertiesMap& props);
};

class TripwireTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTripwireProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
