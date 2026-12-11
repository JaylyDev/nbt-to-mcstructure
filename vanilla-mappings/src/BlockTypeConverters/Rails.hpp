#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.hpp"
#include "Data/VanillaData.hpp"

struct JavaRailProperties {
    std::string shape;
    std::string waterlogged;
    std::string powered = "false";

    static JavaRailProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "shape"),
            getProp(props, "waterlogged", "false"),
            getProp(props, "powered", "false"),
        };
    }
};

struct JavaDetectorRailProperties {
    std::string powered;
    std::string shape;
    std::string waterlogged;

    static JavaDetectorRailProperties fromMap(const JavaPropertiesMap& props) {
        return {
            getProp(props, "powered", "false"),
            getProp(props, "shape"),
            getProp(props, "waterlogged", "false"),
        };
    }
};

struct JavaPoweredRailProperties : JavaDetectorRailProperties {
    static JavaPoweredRailProperties fromMap(const JavaPropertiesMap& props) {
        return {JavaDetectorRailProperties::fromMap(props)};
    }
};

using BedrockRailProperties = RailStates;
using BedrockPoweredRailProperties = GoldenRailStates;
using BedrockDetectorRailProperties = DetectorRailStates;

class RailTypeConverter : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaRailProperties& properties) const {
        BedrockRailProperties states{};
        states.rail_direction = 0;

        if (properties.shape == "north_south") {
            states.rail_direction = 0;
        } else if (properties.shape == "east_west") {
            states.rail_direction = 1;
        } else if (properties.shape == "ascending_east") {
            states.rail_direction = 2;
        } else if (properties.shape == "ascending_west") {
            states.rail_direction = 3;
        } else if (properties.shape == "ascending_north") {
            states.rail_direction = 4;
        } else if (properties.shape == "ascending_south") {
            states.rail_direction = 5;
        } else if (properties.shape == "south_east") {
            states.rail_direction = 6;
        } else if (properties.shape == "south_west") {
            states.rail_direction = 7;
        } else if (properties.shape == "north_west") {
            states.rail_direction = 8;
        } else if (properties.shape == "north_east") {
            states.rail_direction = 9;
        }

        if (id == "minecraft:powered_rail") {
            BedrockPoweredRailProperties poweredStates{};
            poweredStates.rail_data_bit = properties.powered == "true";
            poweredStates.rail_direction = states.rail_direction;
            return toBedrockBlock("minecraft:golden_rail", poweredStates);
        }
        if (id == "minecraft:activator_rail") {
            ActivatorRailStates activatorStates{};
            activatorStates.rail_data_bit = properties.powered == "true";
            activatorStates.rail_direction = states.rail_direction;
            return toBedrockBlock(id, activatorStates);
        }
        if (id == "minecraft:detector_rail") {
            BedrockDetectorRailProperties detectorStates{};
            detectorStates.rail_data_bit = properties.powered == "true";
            detectorStates.rail_direction = states.rail_direction;
            return toBedrockBlock(id, detectorStates);
        }
        return toBedrockBlock(id, states);
    }

    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override {
        return convertTyped(id, JavaRailProperties::fromMap(properties));
    }
};
