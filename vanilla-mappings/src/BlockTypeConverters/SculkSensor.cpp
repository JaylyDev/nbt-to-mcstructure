#include "BlockTypeConverters/SculkSensor.h"

#include "BlockStateConverters/SculkSensorPhase.h"
#include "Data/VanillaData.h"

using BedrockSculkSensorProperties = SculkSensorStates;

JavaSculkSensorProperties JavaSculkSensorProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "power"),
        getProp(props, "sculk_sensor_phase"),
        getProp(props, "waterlogged"),
    };
}

BedrockBlock SculkSensorTypeConverter::convertTyped(const std::string& id, const JavaSculkSensorProperties& properties) const {
    BedrockSculkSensorProperties state{};
    state.sculk_sensor_phase = SculkSensorPhaseStateConverter::fromPhase(properties.sculk_sensor_phase);
    return toBedrockBlock(id, state);
}

BedrockBlock SculkSensorTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaSculkSensorProperties::fromMap(properties));
}
