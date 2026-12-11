#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaRedstoneWireProperties {
    std::string east;
    std::string north;
    std::string power;
    std::string south;
    std::string west;

    static JavaRedstoneWireProperties fromMap(const JavaPropertiesMap& props);
};

class RedstoneWireTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaRedstoneWireProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
