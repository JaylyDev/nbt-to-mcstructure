#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaBrittleIceProperties {
    std::string age;

    static JavaBrittleIceProperties fromMap(const JavaPropertiesMap& props);
};

class BrittleIceTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBrittleIceProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
