#pragma once
#include <functional>

#include "Input/InputCommands.h"
#include "TimeUsings.h"

class InputHandler
{
public:

    InputHandler(std::unique_ptr<InputCommands const>&& inputCommands);

    InputHandler(const InputHandler& other) = delete;
    InputHandler& operator=(const InputHandler& other) = delete;
    InputHandler(InputHandler&& other) noexcept;
    InputHandler& operator=(InputHandler&& other) = delete;

    void Press(const DeviceId deviceId);

    void Release(const DeviceId deviceId);

private:

    void Hold(const DeviceId deviceId) const;

    void StartHoldDelay(const DeviceId deviceId);

    void HoldDelay(const DeviceId deviceId);

    std::unique_ptr<InputCommands const> _inputCommands;

    Duration _timeElapsed{0};

    TimePoint _previousTimePoint;

    std::function<void()>* _subscriptionToTriggerHoldCommand {nullptr};
};
