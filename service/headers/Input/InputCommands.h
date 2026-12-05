#pragma once
#include <memory>

#include "DeviceUsings.h"

struct InputChainStateCommands;
class ICommand;
class HoldCommand;

class InputCommands
{
public:

    InputCommands(InputChainStateCommands&& keyStateCommands);

    InputCommands(const InputCommands& other) = delete;
    InputCommands& operator=(const InputCommands& other) = delete;
    InputCommands(InputCommands&& other) noexcept;
    InputCommands& operator=(InputCommands&& other) = delete;

    void Press(const DeviceId deviceId) const;

    void Hold(const DeviceId deviceId) const;

    void Release(const DeviceId deviceId) const;

    const HoldCommand* GetHoldCommand() const;

private:

    std::unique_ptr<ICommand const> _commandOnPress;
    std::unique_ptr<HoldCommand const> _commandOnHold;
    std::unique_ptr<ICommand const> _commandOnRelease;

};
