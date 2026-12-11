#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaObserverProperties {
    std::string facing;
    std::string powered;

    static JavaObserverProperties fromMap(const JavaPropertiesMap& props);
};

class ObserverTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaObserverProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
