#pragma once

#include "Utilities/Hashing/Hash.h"
#include "CodeUsings.h"
#include "CodeValue.h"
#include "TimeUsings.h"

struct InputEvent
{
    InputEvent() = default;
    InputEvent(uint8_t type, Code code, int value);
    InputEvent(TimePoint timePoint, uint8_t type, Code code, int value);

    CodeValue GetCodeValue() const;

    friend constexpr bool operator==(const InputEvent& lhs, const InputEvent& rhs);

    TimePoint timePoint{};
    uint8_t type {0};
    Code code {0};
    int value {0};
};

constexpr bool operator==(const InputEvent& lhs, const InputEvent& rhs)
{
    return lhs.type == rhs.type && lhs.code == rhs.code && lhs.value == rhs.value;
}

template<>
struct std::hash<InputEvent>
{
    size_t operator()(const InputEvent& inputEvent) const noexcept
    {
        size_t seed {0};
        HashCombine(seed, std::hash<uint8_t>{}(inputEvent.type));
        HashCombine(seed, std::hash<Code>{}(inputEvent.code));
        HashCombine(seed, std::hash<int>{}(inputEvent.value));
        return seed;
    }
};
