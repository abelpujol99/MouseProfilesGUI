#pragma once
#include <memory>

class ICommand;

struct InputChainStateCommands
{
    std::unique_ptr<ICommand const> onPress;

    std::unique_ptr<HoldCommand const> onHold;

    std::unique_ptr<ICommand const> onRelease;
};
