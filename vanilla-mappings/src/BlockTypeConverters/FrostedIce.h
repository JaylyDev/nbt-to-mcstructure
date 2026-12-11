#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaFrostedIceProperties {
    std::string age;

    static JavaFrostedIceProperties fromMap(const JavaPropertiesMap& props);
};

class FrostedIceTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaFrostedIceProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
