#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaNetherWartProperties {
    std::string age;

    static JavaNetherWartProperties fromMap(const JavaPropertiesMap& props);
};

class NetherWartTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaNetherWartProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
