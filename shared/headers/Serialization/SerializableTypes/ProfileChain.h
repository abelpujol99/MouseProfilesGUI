#pragma once

#include <vector>

#include "CommandType.h"
#include "Event/InputEvent.h"

struct ProfileChain
{
    std::vector<CodeValue> codeValueChain;
    CommandType commandType;
    std::vector<InputEvent> inputEvents;
};