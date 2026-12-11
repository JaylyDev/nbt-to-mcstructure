#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaTrialSpawnerProperties {
    std::string ominous;
    std::string trial_spawner_state;

    static JavaTrialSpawnerProperties fromMap(const JavaPropertiesMap& props);
};

class TrialSpawnerTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTrialSpawnerProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
