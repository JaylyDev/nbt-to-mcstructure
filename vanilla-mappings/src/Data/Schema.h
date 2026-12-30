#pragma once

#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

using PropertyValue = std::variant<std::string, int, bool>;
using BedrockProperties = std::vector<std::pair<std::string, PropertyValue>>;
// Sorted lexicographically by key; flat vector avoids per-state RB-tree node overhead.
using JavaPropertiesMap = std::vector<std::pair<std::string, std::string>>;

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

inline std::string getProp(const JavaPropertiesMap& props, std::string_view key, std::string_view fallback = "") {
    for (const auto& [k, v] : props) {
        if (k == key) {
            return v;
        }
    }
    return std::string(fallback);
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
