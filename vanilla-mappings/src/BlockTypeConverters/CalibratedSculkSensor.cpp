#include "BlockTypeConverters/CalibratedSculkSensor.h"

#include "BlockStateConverters/SculkSensorPhase.h"
#include "Data/VanillaData.h"

namespace {
using BedrockCalibratedSculkSensorProperties = CalibratedSculkSensorStates;
}

JavaCalibratedSculkSensorProperties JavaCalibratedSculkSensorProperties::fromMap(const JavaPropertiesMap& props) {
    return {
        getProp(props, "facing", "south"),
        getProp(props, "power", "0"),
        getProp(props, "sculk_sensor_phase", "inactive"),
        getProp(props, "waterlogged", "false"),
    };
}

BedrockBlock CalibratedSculkSensorTypeConverter::convertTyped(const std::string& id, const JavaCalibratedSculkSensorProperties& properties) const {
    BedrockCalibratedSculkSensorProperties state;
    state.minecraft_cardinal_direction = properties.facing.empty() ? "south" : properties.facing;
    state.sculk_sensor_phase = SculkSensorPhaseStateConverter::fromPhase(properties.sculk_sensor_phase);

    return toBedrockBlock(id, state);
}

BedrockBlock CalibratedSculkSensorTypeConverter::convert(const std::string& id, const JavaPropertiesMap& properties) const {
    return convertTyped(id, JavaCalibratedSculkSensorProperties::fromMap(properties));
}
