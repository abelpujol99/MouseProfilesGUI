#include "Event/CodeValueChain.h"

void CodeValueChain::AddCodeValue(CodeValue codeValue)
{
    if (size == MAX_INPUT_EVENT_CHAIN)
    {
        return;
    }

    chain.at(size++) = codeValue;
}

void CodeValueChain::AddCodeValue(Code code, int value)
{

    if (size == MAX_INPUT_EVENT_CHAIN)
    {
        return;
    }

    chain.at(size++) = {code, value};
}
