#pragma once
#include <array>
#include <cstdint>
#include <functional>

#include "Utilities/Hashing/Hash.h"
#include "CodeValue.h"
#include "InputChainDefines.h"

struct CodeValueChain
{
    void AddCodeValue(CodeValue codeValue);
    void AddCodeValue(Code code, int value);

    constexpr bool operator==(const CodeValueChain& other) const;

    uint8_t size{0};

    std::array<CodeValue, MAX_INPUT_EVENT_CHAIN> chain{};
};

constexpr bool CodeValueChain::operator==(const CodeValueChain& other) const
{
    if (size != other.size)
    {
        return false;
    }

    return chain == other.chain;
}

struct CodeValueChainHash
{
    size_t operator()(const CodeValueChain& codeChain) const
    {
        std::array<CodeValue, MAX_INPUT_EVENT_CHAIN> chain {codeChain.chain};

        size_t seed {codeChain.size};

        for (uint8_t i{0}; i < codeChain.size; ++i)
        {
            HashCombine(seed, std::hash<CodeValue>{}(chain.at(i)));
        }
        return seed;
    }
};