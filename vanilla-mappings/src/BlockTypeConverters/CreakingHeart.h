#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaCreakingHeartProperties {
    std::string axis;
    std::string creaking_heart_state;
    std::string natural;

    static JavaCreakingHeartProperties fromMap(const JavaPropertiesMap& props);
};

class CreakingHeartTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaCreakingHeartProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
