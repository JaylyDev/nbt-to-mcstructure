#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaTrialSpawnerProperties {
    std::string ominous;
    std::string trial_spawner_state;

    static JavaTrialSpawnerProperties fromMap(const JavaPropertiesMap& props) {
        return {
            .ominous = getProp(props, "ominous"),
            .trial_spawner_state = getProp(props, "trial_spawner_state"),
        };
    }
};

using BedrockTrialSpawnerProperties = TrialSpawnerStates;

class TrialSpawnerTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaTrialSpawnerProperties& /*properties*/) const {
        BedrockTrialSpawnerProperties state{};
        // implement
        return toBedrockBlock(id, state);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaTrialSpawnerProperties::fromMap(properties));
    }
};
