#pragma once

#include <string>
#include "BlockTypeConverters/BaseClass.h"

struct JavaLecternProperties {
    std::string facing;
    std::string has_book;
    std::string powered;

    static JavaLecternProperties fromMap(const JavaPropertiesMap& props);
};

class LecternTypeConverter final : public BlockTypeConverterBase {
public:
    BedrockBlock convertTyped(const std::string& id, const JavaLecternProperties& properties) const;
    BedrockBlock convert(const std::string& id, const JavaPropertiesMap& properties) const override;
};
