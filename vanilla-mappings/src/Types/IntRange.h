#pragma once

#include <compare>
#include <concepts>
#include <stdexcept>
#include <string>

template <int Min, int Max>
class IntRange {
    static_assert(Min <= Max, "IntRange Min must be <= Max");

public:
    static constexpr int min_value = Min;
    static constexpr int max_value = Max;

    constexpr IntRange() noexcept : value_(Min) {}

    template <typename T>
        requires std::same_as<T, int>
    consteval IntRange(T value) : value_(value) {
        if (value < Min || value > Max) {
            throw "IntRange value out of bounds";
        }
    }

    template <int OtherMin, int OtherMax>
        requires (OtherMin >= Min && OtherMax <= Max)
    constexpr IntRange(IntRange<OtherMin, OtherMax> other) noexcept : value_(other.value()) {}

    static IntRange fromRuntime(int value) {
        if (value < Min || value > Max) {
            throw std::out_of_range("IntRange value out of bounds");
        }
        IntRange result;
        result.value_ = value;
        return result;
    }

    constexpr int value() const noexcept { return value_; }

    constexpr bool operator==(const IntRange&) const noexcept = default;
    constexpr auto operator<=>(const IntRange&) const noexcept = default;

private:
    int value_;
};

template <int Min, int Max>
inline IntRange<Min, Max> parseIntRange(const std::string& str) {
    return IntRange<Min, Max>::fromRuntime(std::stoi(str));
}
