#include "Data/MinecraftBlocks.h"

#include <cstdint>
#include <fstream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include <nlohmann/json.hpp>

namespace {

std::unique_ptr<MinecraftBlocksData> g_blocksData;

std::string readFileBytes(const std::filesystem::path& path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open JSON file: " + path.string());
    }
    const std::streampos endPos = file.tellg();
    if (endPos < 0) {
        throw std::runtime_error("Failed to determine size of JSON file: " + path.string());
    }
    std::string buf(static_cast<std::size_t>(endPos), '\0');
    if (endPos > 0) {
        file.seekg(0, std::ios::beg);
        if (!file.read(buf.data(), endPos)) {
            throw std::runtime_error("Failed to read JSON file: " + path.string());
        }
    }
    return buf;
}

class SkipMixin {
protected:
    bool skipping = false;
    std::size_t skipDepth = 0;

    void startSkip() {
        skipping = true;
        skipDepth = 0;
    }

    bool skipScalar() {
        if (skipDepth == 0) {
            skipping = false;
        }
        return true;
    }

    bool skipContainerStart() {
        ++skipDepth;
        return true;
    }

    bool skipContainerEnd() {
        if (skipDepth == 0) {
            return false;
        }
        --skipDepth;
        if (skipDepth == 0) {
            skipping = false;
        }
        return true;
    }
};

// Runtime-unused fields (default, block_set_type, color) are skipped.
class JavaBlocksSaxHandler final : public nlohmann::json_sax<nlohmann::json>, private SkipMixin {
public:
    explicit JavaBlocksSaxHandler(std::map<std::string, JavaBlock>& out) : target(out) {}

    bool isComplete() const {
        return state == State::Done;
    }

    bool null() override {
        return skipping ? skipScalar() : false;
    }

    bool boolean(bool) override {
        return skipping ? skipScalar() : false;
    }

    bool number_integer(number_integer_t val) override {
        if (skipping) {
            return skipScalar();
        }
        if (state != State::StateId ||
            val < std::numeric_limits<int>::min() ||
            val > std::numeric_limits<int>::max()) {
            return false;
        }
        currentState.id = static_cast<int>(val);
        state = State::StateObj;
        return true;
    }

    bool number_unsigned(number_unsigned_t val) override {
        if (skipping) {
            return skipScalar();
        }
        if (state != State::StateId ||
            val > static_cast<number_unsigned_t>(std::numeric_limits<int>::max())) {
            return false;
        }
        currentState.id = static_cast<int>(val);
        state = State::StateObj;
        return true;
    }

    bool number_float(number_float_t, const string_t&) override {
        return skipping ? skipScalar() : false;
    }

    bool string(string_t& val) override {
        if (skipping) {
            return skipScalar();
        }
        switch (state) {
            case State::DefType:
                currentDef.type = std::move(val);
                hasDefType = true;
                state = State::Def;
                return true;
            case State::BlockPropValues:
                currentPropValues.push_back(std::move(val));
                return true;
            case State::StatePropValue:
                currentState.properties.insert_or_assign(std::move(currentStatePropKey), std::move(val));
                state = State::StateProps;
                return true;
            default:
                return false;
        }
    }

    bool binary(binary_t&) override {
        return skipping ? skipScalar() : false;
    }

    bool start_object(std::size_t) override {
        if (skipping) {
            return skipContainerStart();
        }
        switch (state) {
            case State::Root:
                state = State::Top;
                return true;
            case State::BlockWait:
                currentBlock = JavaBlock{};
                state = State::Block;
                return true;
            case State::DefWait:
                currentDef = JavaBlockDefinition{};
                hasDefType = false;
                state = State::Def;
                return true;
            case State::BlockPropsWait:
                state = State::BlockProps;
                return true;
            case State::States:
                currentState = JavaBlockState{};
                state = State::StateObj;
                return true;
            case State::StatePropsWait:
                state = State::StateProps;
                return true;
            default:
                return false;
        }
    }

    bool end_object() override {
        if (skipping) {
            return skipContainerEnd();
        }
        switch (state) {
            case State::Top:
                state = State::Done;
                return true;
            case State::Block:
                target.insert_or_assign(std::move(currentBlockId), std::move(currentBlock));
                state = State::Top;
                return true;
            case State::Def:
                if (!hasDefType) {
                    return false;
                }
                currentBlock.definition = std::move(currentDef);
                state = State::Block;
                return true;
            case State::BlockProps:
                state = State::Block;
                return true;
            case State::StateObj:
                currentBlock.states.push_back(std::move(currentState));
                state = State::States;
                return true;
            case State::StateProps:
                state = State::StateObj;
                return true;
            default:
                return false;
        }
    }

    bool start_array(std::size_t) override {
        if (skipping) {
            return skipContainerStart();
        }
        switch (state) {
            case State::BlockPropValuesWait:
                currentPropValues.clear();
                state = State::BlockPropValues;
                return true;
            case State::StatesWait:
                currentBlock.states.clear();
                state = State::States;
                return true;
            default:
                return false;
        }
    }

    bool end_array() override {
        if (skipping) {
            return skipContainerEnd();
        }
        switch (state) {
            case State::BlockPropValues:
                currentBlock.properties.insert_or_assign(std::move(currentPropKey), std::move(currentPropValues));
                state = State::BlockProps;
                return true;
            case State::States:
                state = State::Block;
                return true;
            default:
                return false;
        }
    }

    bool key(string_t& val) override {
        if (skipping) {
            return skipDepth > 0;
        }
        switch (state) {
            case State::Top:
                currentBlockId = std::move(val);
                state = State::BlockWait;
                return true;
            case State::Block:
                if (val == "definition") {
                    state = State::DefWait;
                } else if (val == "properties") {
                    state = State::BlockPropsWait;
                } else if (val == "states") {
                    state = State::StatesWait;
                } else {
                    startSkip();
                }
                return true;
            case State::Def:
                if (val == "type") {
                    state = State::DefType;
                } else {
                    startSkip();
                }
                return true;
            case State::BlockProps:
                currentPropKey = std::move(val);
                state = State::BlockPropValuesWait;
                return true;
            case State::StateObj:
                if (val == "id") {
                    state = State::StateId;
                } else if (val == "properties") {
                    state = State::StatePropsWait;
                } else {
                    startSkip();
                }
                return true;
            case State::StateProps:
                currentStatePropKey = std::move(val);
                state = State::StatePropValue;
                return true;
            default:
                return false;
        }
    }

    bool parse_error(std::size_t, const std::string&, const nlohmann::json::exception& ex) override {
        throw std::runtime_error(ex.what());
    }

private:
    enum class State {
        Root,
        Top,
        BlockWait,
        Block,
        DefWait,
        Def,
        DefType,
        BlockPropsWait,
        BlockProps,
        BlockPropValuesWait,
        BlockPropValues,
        StatesWait,
        States,
        StateObj,
        StateId,
        StatePropsWait,
        StateProps,
        StatePropValue,
        Done,
    };

    std::map<std::string, JavaBlock>& target;
    State state = State::Root;
    std::string currentBlockId;
    JavaBlock currentBlock;
    JavaBlockDefinition currentDef;
    bool hasDefType = false;
    std::string currentPropKey;
    std::vector<std::string> currentPropValues;
    JavaBlockState currentState;
    std::string currentStatePropKey;
};

// Runtime-unused fields (block_properties, raw_id, serialization_id, module_type, name, vanilla_data_type) are skipped.
class BedrockBlocksSaxHandler final : public nlohmann::json_sax<nlohmann::json>, private SkipMixin {
public:
    explicit BedrockBlocksSaxHandler(MojangBlocks& out) : target(out) {
        target.data_items.reserve(1600);
    }

    bool isComplete() const {
        return state == State::Done && hasDataItems;
    }

    bool null() override {
        return skipping ? skipScalar() : false;
    }

    bool boolean(bool) override {
        return skipping ? skipScalar() : false;
    }

    bool number_integer(number_integer_t) override {
        return skipping ? skipScalar() : false;
    }

    bool number_unsigned(number_unsigned_t) override {
        return skipping ? skipScalar() : false;
    }

    bool number_float(number_float_t, const string_t&) override {
        return skipping ? skipScalar() : false;
    }

    bool string(string_t& val) override {
        if (skipping) {
            return skipScalar();
        }
        switch (state) {
            case State::ItemName:
                currentItem.name = std::move(val);
                hasItemName = true;
                state = State::Item;
                return true;
            case State::ItemPropName:
                currentProp.name = std::move(val);
                hasPropName = true;
                state = State::ItemProp;
                return true;
            default:
                return false;
        }
    }

    bool binary(binary_t&) override {
        return skipping ? skipScalar() : false;
    }

    bool start_object(std::size_t) override {
        if (skipping) {
            return skipContainerStart();
        }
        switch (state) {
            case State::Root:
                state = State::Top;
                return true;
            case State::DataItems:
                currentItem = BedrockDataItem{};
                hasItemName = false;
                state = State::Item;
                return true;
            case State::ItemProps:
                currentProp = BedrockDataItemProperty{};
                hasPropName = false;
                state = State::ItemProp;
                return true;
            default:
                return false;
        }
    }

    bool end_object() override {
        if (skipping) {
            return skipContainerEnd();
        }
        switch (state) {
            case State::Top:
                if (!hasDataItems) {
                    return false;
                }
                state = State::Done;
                return true;
            case State::Item:
                if (!hasItemName) {
                    return false;
                }
                target.data_items.push_back(std::move(currentItem));
                state = State::DataItems;
                return true;
            case State::ItemProp:
                if (!hasPropName) {
                    return false;
                }
                currentItem.properties.push_back(std::move(currentProp));
                state = State::ItemProps;
                return true;
            default:
                return false;
        }
    }

    bool start_array(std::size_t) override {
        if (skipping) {
            return skipContainerStart();
        }
        switch (state) {
            case State::DataItemsWait:
                target.data_items.clear();
                hasDataItems = true;
                state = State::DataItems;
                return true;
            case State::ItemPropsWait:
                currentItem.properties.clear();
                state = State::ItemProps;
                return true;
            default:
                return false;
        }
    }

    bool end_array() override {
        if (skipping) {
            return skipContainerEnd();
        }
        switch (state) {
            case State::DataItems:
                state = State::Top;
                return true;
            case State::ItemProps:
                state = State::Item;
                return true;
            default:
                return false;
        }
    }

    bool key(string_t& val) override {
        if (skipping) {
            return skipDepth > 0;
        }
        switch (state) {
            case State::Top:
                if (val == "data_items") {
                    state = State::DataItemsWait;
                } else {
                    startSkip();
                }
                return true;
            case State::Item:
                if (val == "name") {
                    state = State::ItemName;
                } else if (val == "properties") {
                    state = State::ItemPropsWait;
                } else {
                    startSkip();
                }
                return true;
            case State::ItemProp:
                if (val == "name") {
                    state = State::ItemPropName;
                } else {
                    startSkip();
                }
                return true;
            default:
                return false;
        }
    }

    bool parse_error(std::size_t, const std::string&, const nlohmann::json::exception& ex) override {
        throw std::runtime_error(ex.what());
    }

private:
    enum class State {
        Root,
        Top,
        DataItemsWait,
        DataItems,
        Item,
        ItemName,
        ItemPropsWait,
        ItemProps,
        ItemProp,
        ItemPropName,
        Done,
    };

    MojangBlocks& target;
    State state = State::Root;
    bool hasDataItems = false;
    BedrockDataItem currentItem;
    bool hasItemName = false;
    BedrockDataItemProperty currentProp;
    bool hasPropName = false;
};

template <typename Handler>
void parseJsonSax(const std::filesystem::path& path, Handler& handler) {
    const std::string buf = readFileBytes(path);
    if (!nlohmann::json::sax_parse(buf.begin(), buf.end(), &handler, nlohmann::json::input_format_t::json, true) ||
        !handler.isComplete()) {
        throw std::runtime_error("Invalid JSON structure in " + path.string());
    }
}

}  // namespace

std::filesystem::path getDefaultDataDir() {
#ifdef VANILLA_MAPPINGS_DATA_DIR
    return std::filesystem::path(VANILLA_MAPPINGS_DATA_DIR);
#elif defined(VANILLA_MAPPINGS_DIR)
    return std::filesystem::path(VANILLA_MAPPINGS_DIR) / "data";
#else
    return std::filesystem::current_path() / "data";
#endif
}

MinecraftBlocksData loadMinecraftBlocks(const std::filesystem::path& dataDir) {
    MinecraftBlocksData data;
    JavaBlocksSaxHandler javaHandler(data.javaBlocks);
    parseJsonSax(dataDir / "java-blocks.json", javaHandler);
    BedrockBlocksSaxHandler bedrockHandler(data.bedrockBlocks);
    parseJsonSax(dataDir / "bedrock-blocks.json", bedrockHandler);
    return data;
}

void initMinecraftBlocks(const std::filesystem::path& dataDir) {
    g_blocksData = std::make_unique<MinecraftBlocksData>(loadMinecraftBlocks(dataDir));
}

const MinecraftBlocksData& getMinecraftBlocks() {
    if (!g_blocksData) {
        initMinecraftBlocks();
    }
    return *g_blocksData;
}
