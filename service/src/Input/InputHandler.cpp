#include "Input/InputHandler.h"

#include "Command/HoldCommand.h"
#include "Command/ICommand.h"
#include "Managers/DevicesManager.h"

InputHandler::InputHandler(std::unique_ptr<InputCommands const>&& inputCommands) : _inputCommands(std::move(inputCommands))
{}

InputHandler::InputHandler(InputHandler&& other) noexcept :
    _inputCommands(std::move(other._inputCommands)),
    _timeElapsed(std::move(other._timeElapsed)),
    _previousTimePoint(std::move(other._previousTimePoint)),
    _subscriptionToTriggerHoldCommand(std::move(other._subscriptionToTriggerHoldCommand))
{}

void InputHandler::Press(DeviceId deviceId)
{
    _inputCommands->Press(deviceId);

    if (_inputCommands->GetHoldCommand() == nullptr)
    {
        return;
    }

    _previousTimePoint = SystemClock::now();

    _subscriptionToTriggerHoldCommand = DevicesManager::GetInstance().SubscribeToTriggerKeyHoldCommand([&, deviceId]()
    {
        StartHoldDelay(deviceId);
    });
}

void InputHandler::Hold(DeviceId deviceId) const
{
    _inputCommands->Hold(deviceId);
}

void InputHandler::Release(DeviceId deviceId)
{
    DevicesManager::GetInstance().UnsubscribeToTriggerKeyHoldCommand(std::move(_subscriptionToTriggerHoldCommand));

    _inputCommands->Release(deviceId);
}

void InputHandler::StartHoldDelay(DeviceId deviceId)
{
    TimePoint currentTimePoint {SystemClock::now()};

    Duration difference {currentTimePoint - _previousTimePoint};

    _timeElapsed += difference;

    _previousTimePoint = currentTimePoint;

    if (_inputCommands->GetHoldCommand()->GetMillisToStart() > _timeElapsed)
    {
        return;
    }

    Hold(deviceId);

    _timeElapsed = Duration(0);

    DevicesManager::GetInstance().UnsubscribeToTriggerKeyHoldCommand(std::move(_subscriptionToTriggerHoldCommand));

    _subscriptionToTriggerHoldCommand = DevicesManager::GetInstance().SubscribeToTriggerKeyHoldCommand([&, deviceId]()
    {
        HoldDelay(deviceId);
    });
}

void InputHandler::HoldDelay(DeviceId deviceId)
{
    TimePoint currentTimePoint {SystemClock::now()};

    Duration difference {currentTimePoint - _previousTimePoint};

    _timeElapsed += difference;

    _previousTimePoint = currentTimePoint;

    if (_inputCommands->GetHoldCommand()->GetMillisToRepeat() > _timeElapsed)
    {
        return;
    }

    Hold(deviceId);

    _timeElapsed = Duration(0);
}