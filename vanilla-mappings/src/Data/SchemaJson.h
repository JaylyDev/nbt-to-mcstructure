#pragma once

#include <algorithm>
#include <nlohmann/json.hpp>
#include "Data/Schema.h"

inline void from_json(const nlohmann::json& j, JavaBlockDefinition& d) {
    j.at("type").get_to(d.type);
    if (j.contains("block_set_type") && j["block_set_type"].is_string()) {
        d.block_set_type = j["block_set_type"].get<std::string>();
    }
    if (j.contains("color") && j["color"].is_string()) {
        d.color = j["color"].get<std::string>();
    }
}

inline void from_json(const nlohmann::json& j, JavaBlockState& s) {
    s.is_default = j.value("default", false);
    s.id = j.value("id", 0);
    s.properties.clear();
    if (j.contains("properties") && j["properties"].is_object()) {
        const auto& propsJson = j.at("properties");
        s.properties.reserve(propsJson.size());
        for (const auto& [key, value] : propsJson.items()) {
            s.properties.emplace_back(key, value.get<std::string>());
        }
        auto byKey = [](const auto& a, const auto& b) {
            return a.first < b.first;
        };
        if (!std::is_sorted(s.properties.begin(), s.properties.end(), byKey)) {
            std::sort(s.properties.begin(), s.properties.end(), byKey);
        }
    }
}

inline void from_json(const nlohmann::json& j, JavaBlock& b) {
    if (j.contains("definition") && j["definition"].is_object()) {
        JavaBlockDefinition def;
        from_json(j.at("definition"), def);
        b.definition = std::move(def);
    }
    if (j.contains("properties") && j["properties"].is_object()) {
        j.at("properties").get_to(b.properties);
    }
    if (j.contains("states") && j["states"].is_array()) {
        j.at("states").get_to(b.states);
    }
}

inline void from_json(const nlohmann::json& j, BedrockBlockPropertyValue& v) {
    const auto& raw = j.at("value");
    if (raw.is_boolean()) {
        v.value = raw.get<bool>();
    } else if (raw.is_number_integer()) {
        v.value = raw.get<int>();
    } else {
        v.value = raw.get<std::string>();
    }
}

inline void from_json(const nlohmann::json& j, BedrockBlockProperty& p) {
    j.at("name").get_to(p.name);
    j.at("type").get_to(p.type);
    j.at("values").get_to(p.values);
}

inline void from_json(const nlohmann::json& j, BedrockDataItemProperty& p) {
    j.at("name").get_to(p.name);
}

inline void from_json(const nlohmann::json& j, BedrockDataItem& item) {
    j.at("name").get_to(item.name);
    if (j.contains("properties") && j["properties"].is_array()) {
        j.at("properties").get_to(item.properties);
    }
    item.raw_id = j.value("raw_id", 0);
    if (j.contains("serialization_id")) {
        if (j["serialization_id"].is_string()) {
            item.serialization_id = j["serialization_id"].get<std::string>();
        } else if (j["serialization_id"].is_number_integer()) {
            item.serialization_id = std::to_string(j["serialization_id"].get<int>());
        }
    }
}

inline void from_json(const nlohmann::json& j, MojangBlocks& m) {
    j.at("block_properties").get_to(m.block_properties);
    j.at("data_items").get_to(m.data_items);
    m.module_type = j.value("module_type", "");
    m.name = j.value("name", "");
    m.vanilla_data_type = j.value("vanilla_data_type", "");
}
