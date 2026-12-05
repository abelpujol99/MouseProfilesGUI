#pragma once
#include "DeviceUsings.h"
#include "TimeUsings.h"

class ICommand;

class HoldCommand
{
public:

    HoldCommand(std::unique_ptr<ICommand>&& command, Duration&& millisToStart, Duration&& millisToRepeat);

    HoldCommand(const HoldCommand& other) = delete;
    HoldCommand operator=(const HoldCommand& other) = delete;
    HoldCommand(HoldCommand&& other) noexcept;
    HoldCommand operator=(HoldCommand&& other) = delete;

    const Duration GetMillisToStart() const;

    const Duration GetMillisToRepeat() const;

    void ExecuteCommand(const DeviceId deviceId) const;

private:

    std::unique_ptr<ICommand const> _command;

    const Duration _millisToStart;

    const Duration _millisToRepeatCommand;
};
