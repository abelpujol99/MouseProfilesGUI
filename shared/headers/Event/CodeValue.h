#pragma once
#include <functional>

#include "CodeUsings.h"
#include "Utilities/Hashing/Hash.h"

struct CodeValue
{
    CodeValue() = default;
    CodeValue(Code code, int value);

    constexpr bool operator==(const CodeValue& other) const;

    Code code{0};
    int value{0};
};

constexpr bool CodeValue::operator==(const CodeValue& other) const
{
    return code == other.code && value == other.value;
}

template<>
struct std::hash<CodeValue>
{
    size_t operator()(const CodeValue& codeValue) const noexcept
    {
        size_t seed {0};
        HashCombine(seed, std::hash<Code>{}(codeValue.code));
        HashCombine(seed, std::hash<int>{}(codeValue.value));
        return seed;
    }
};