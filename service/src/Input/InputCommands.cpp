#include "Input/InputCommands.h"

#include "Command/HoldCommand.h"
#include "Command/ICommand.h"
#include "Input/InputChain/InputChainStateCommands.h"

InputCommands::InputCommands(InputChainStateCommands&& keyStateCommands) : _commandOnPress(std::move(keyStateCommands.onPress)),
    _commandOnHold(std::move(keyStateCommands.onHold)), _commandOnRelease(std::move(keyStateCommands.onRelease))
{}

InputCommands::InputCommands(InputCommands&& other) noexcept :
    _commandOnPress(std::move(other._commandOnPress)),
    _commandOnHold(std::move(other._commandOnHold)),
    _commandOnRelease(std::move(other._commandOnRelease))
{}

void InputCommands::Press(const DeviceId deviceId) const
{
    if (_commandOnPress == nullptr)
    {
        return;
    }

    _commandOnPress->Execute(deviceId);
}

void InputCommands::Hold(const DeviceId deviceId) const
{
    if (_commandOnHold == nullptr)
    {
        return;
    }

    _commandOnHold->ExecuteCommand(deviceId);
}

void InputCommands::Release(const DeviceId deviceId) const
{
    if (_commandOnRelease == nullptr)
    {
        return;
    }

    _commandOnRelease->Execute(deviceId);
}

const HoldCommand* InputCommands::GetHoldCommand() const
{
    return _commandOnHold.get();
}
