#include "BlockTypeConverters/TrialSpawner.h"
#include "Data/VanillaData.h"

namespace {
using BedrockTrialSpawnerProperties = TrialSpawnerStates;
}

JavaTrialSpawnerProperties JavaTrialSpawnerProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        .ominous = getProp(props, "ominous"),
        .trial_spawner_state = getProp(props, "trial_spawner_state"),
    };
}

BedrockBlock TrialSpawnerTypeConverter::convertTyped(const std::string& id, const JavaTrialSpawnerProperties& /*properties*/) const {
    BedrockTrialSpawnerProperties state{};
    // implement
    return toBedrockBlock(id, state);
}

BedrockBlock TrialSpawnerTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaTrialSpawnerProperties::fromMap(properties));
}
