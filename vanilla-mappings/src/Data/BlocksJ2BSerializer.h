#pragma once

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
#include <nlohmann/json.hpp>

struct BlockJ2BEntry {
    int id;
    std::string javaKey;
    std::string bedrockVal;
};

// Matches nlohmann::ordered_map::operator[]: first insertion position wins, last value wins.
inline std::vector<std::size_t> dedupBlockJ2BEntries(const std::vector<BlockJ2BEntry>& entries) {
    std::vector<std::size_t> uniqueIndices;
    uniqueIndices.reserve(entries.size());
    std::unordered_map<std::string_view, std::size_t> keyToOutputPos;
    keyToOutputPos.reserve(entries.size());
    for (std::size_t i = 0; i < entries.size(); ++i) {
        const auto [it, inserted] = keyToOutputPos.emplace(entries[i].javaKey, uniqueIndices.size());
        if (inserted) {
            uniqueIndices.push_back(i);
        } else {
            uniqueIndices[it->second] = i;
        }
    }
    return uniqueIndices;
}

inline void appendJsonEscaped(std::string& out, std::string_view value) {
    static constexpr char kHex[] = "0123456789abcdef";
    const std::size_t startSize = out.size();
    std::size_t runStart = 0;

    for (std::size_t i = 0; i < value.size(); ++i) {
        const unsigned char ch = static_cast<unsigned char>(value[i]);
        if (ch >= 0x20 && ch <= 0x7F && ch != '"' && ch != '\\') {
            continue;
        }
        if (i > runStart) {
            out.append(value.data() + runStart, i - runStart);
        }
        if (ch >= 0x80) {
            // Fall back to nlohmann::json for UTF-8 validation and escaping.
            out.resize(startSize);
            const std::string dumped = nlohmann::json(value).dump();
            out.append(dumped.data() + 1, dumped.size() - 2);
            return;
        }
        switch (ch) {
            case '"': out.append("\\\"", 2); break;
            case '\\': out.append("\\\\", 2); break;
            case '\b': out.append("\\b", 2); break;
            case '\f': out.append("\\f", 2); break;
            case '\n': out.append("\\n", 2); break;
            case '\r': out.append("\\r", 2); break;
            case '\t': out.append("\\t", 2); break;
            default: {
                const char buf[6] = {'\\', 'u', '0', '0', kHex[(ch >> 4) & 0x0F], kHex[ch & 0x0F]};
                out.append(buf, 6);
                break;
            }
        }
        runStart = i + 1;
    }

    if (runStart < value.size()) {
        out.append(value.data() + runStart, value.size() - runStart);
    }
}

inline std::string serializeBlocksJ2B(
    const std::vector<BlockJ2BEntry>& entries,
    const std::vector<std::size_t>& uniqueIndices
) {
    if (uniqueIndices.empty()) {
        return "{}";
    }

#ifdef _WIN32
    constexpr std::string_view kNewline = "\r\n";
#else
    constexpr std::string_view kNewline = "\n";
#endif

    std::size_t estimatedSize = 1 + kNewline.size() + 1;
    const std::size_t perEntryOverhead = 9 + kNewline.size();
    for (const std::size_t idx : uniqueIndices) {
        const auto& entry = entries[idx];
        estimatedSize += entry.javaKey.size() + entry.bedrockVal.size() + perEntryOverhead;
    }

    std::string out;
    out.reserve(estimatedSize);
    out.push_back('{');
    out.append(kNewline);

    for (std::size_t i = 0; i < uniqueIndices.size(); ++i) {
        const auto& entry = entries[uniqueIndices[i]];
        out.append("  \"", 3);
        appendJsonEscaped(out, entry.javaKey);
        out.append("\": \"", 4);
        appendJsonEscaped(out, entry.bedrockVal);
        out.push_back('"');
        if (i + 1 < uniqueIndices.size()) {
            out.push_back(',');
        }
        out.append(kNewline);
    }

    out.push_back('}');
    return out;
}

inline void writeStringFile(const std::filesystem::path& path, const std::string& content) {
    std::ofstream out(path, std::ios::binary);
    if (!out.is_open()) {
        throw std::runtime_error("Failed to open output JSON file: " + path.string());
    }
    out.write(content.data(), static_cast<std::streamsize>(content.size()));
    if (!out.good()) {
        throw std::runtime_error("Failed to write output JSON file: " + path.string());
    }
}
