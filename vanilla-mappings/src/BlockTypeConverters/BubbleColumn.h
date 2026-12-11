#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaBubbleColumnProperties {
    std::string drag;

    static JavaBubbleColumnProperties fromMap(const JavaPropertiesMap& props);
};

class BubbleColumnTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaBubbleColumnProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
