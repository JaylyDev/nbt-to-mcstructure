#pragma once

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include "Data/Schema.hpp"

const std::unordered_map<std::string, std::string>& getBlockIdsMap();
const std::unordered_set<std::string>& getUnobtainableBlocks();
std::string mapBlockId(const std::string& id);

struct BedrockBlock {
    std::string name;
    BedrockProperties properties;
};

template <typename States>
inline BedrockBlock toBedrockBlock(std::string name, const States& states) {
    return {std::move(name), states.toProperties()};
}

class BlockTypeConverterBase {
public:
    virtual ~BlockTypeConverterBase() = default;
    virtual BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const = 0;
    static void assertBlock(const BedrockBlock& block);
};

class EmptyBlockTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
