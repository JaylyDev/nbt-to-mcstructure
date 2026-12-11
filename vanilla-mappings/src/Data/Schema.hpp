#pragma once

#include <map>
#include <optional>
#include <string>
#include <utility>
#include <variant>
#include <vector>
#include <nlohmann/json.hpp>

using PropertyValue = std::variant<std::string, int, bool>;
using BedrockProperties = std::vector<std::pair<std::string, PropertyValue>>;
using JavaPropertiesMap = std::map<std::string, std::string>;

struct JavaBlockDefinition {
    std::string type;
    std::optional<std::string> block_set_type;
    std::optional<std::string> color;
};

struct JavaBlockState {
    bool is_default = false;
    int id = 0;
    JavaPropertiesMap properties;
};

struct JavaBlock {
    std::optional<JavaBlockDefinition> definition;
    std::map<std::string, std::vector<std::string>> properties;
    std::vector<JavaBlockState> states;
};

struct BlockType {
    std::map<std::string, std::vector<std::string>> properties;
};

struct BedrockBlockPropertyValue {
    PropertyValue value;
};

struct BedrockBlockProperty {
    std::string name;
    std::string type;
    std::vector<BedrockBlockPropertyValue> values;
};

struct BedrockDataItemProperty {
    std::string name;
};

struct BedrockDataItem {
    std::string name;
    std::vector<BedrockDataItemProperty> properties;
    int raw_id = 0;
    std::string serialization_id;
};

struct MojangBlocks {
    std::vector<BedrockBlockProperty> block_properties;
    std::vector<BedrockDataItem> data_items;
    std::string module_type;
    std::string name;
    std::string vanilla_data_type;
};

inline std::string getProp(const JavaPropertiesMap& props, const std::string& key, const std::string& fallback = "") {
    if (auto it = props.find(key); it != props.end()) {
        return it->second;
    }
    return fallback;
}

inline std::string formatPropertyValue(const PropertyValue& value) {
    if (const auto* s = std::get_if<std::string>(&value)) {
        return *s;
    }
    if (const auto* i = std::get_if<int>(&value)) {
        return std::to_string(*i);
    }
    return std::get<bool>(value) ? "true" : "false";
}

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
    if (j.contains("properties") && j["properties"].is_object()) {
        j.at("properties").get_to(s.properties);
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
