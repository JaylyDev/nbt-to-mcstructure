#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaDoorProperties {
    std::string facing;
    std::string half;
    std::string hinge;
    std::string open;
    std::string powered;

    static JavaDoorProperties fromMap(const JavaPropertiesMap& props);
};

class DoorTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaDoorProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
