#include "Command/HoldCommand.h"

#include "Command/ICommand.h"

HoldCommand::HoldCommand(std::unique_ptr<ICommand>&& command, Duration&& millisToStart, Duration&& millisToRepeat) :
    _command(std::move(command)), _millisToStart(millisToStart), _millisToRepeatCommand(millisToRepeat)
{}

HoldCommand::HoldCommand(HoldCommand&& other) noexcept :
    _command(std::move(other._command)),
    _millisToStart(std::move(other._millisToStart)),
    _millisToRepeatCommand(std::move(other._millisToRepeatCommand))
{}

const Duration HoldCommand::GetMillisToStart() const
{
    return _millisToStart;
}

const Duration HoldCommand::GetMillisToRepeat() const
{
    return _millisToRepeatCommand;
}

void HoldCommand::ExecuteCommand(const DeviceId deviceId) const
{
    _command->Execute(deviceId);
}
