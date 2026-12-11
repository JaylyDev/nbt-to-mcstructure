#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaFenceGateProperties {
    std::string facing;
    std::string in_wall;
    std::string open;
    std::string powered;

    static JavaFenceGateProperties fromMap(const JavaPropertiesMap& props);
};

class FenceGateTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaFenceGateProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
