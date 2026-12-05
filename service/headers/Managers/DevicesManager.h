#pragma once

#include <memory>
#include <queue>
#include <unordered_map>

#include "DeviceUsings.h"
#include "Device/DeviceWrapper.h"
#include "Event/InputEvent.h"
#include "InformationBus/InformationBus.h"
#include "Notification/NotificationBus.h"
#include "Trigger/TriggerBus.h"
#include "Utilities/Usings/PlatformUsings.h"

class InputEventChain;
class VirtualDeviceData;

class DevicesManager
{
public:

    ~DevicesManager() noexcept;

    DevicesManager(const DevicesManager& other) = delete;
    DevicesManager& operator=(const DevicesManager& other) = delete;

    static DevicesManager& GetInstance();

    void Start();

    void Loop();

    void CreateVirtualDeviceWrapper(DeviceId deviceId, VirtualDeviceData&& virtualDeviceData, PlatformListenerData&& platformListenerData);

    void RegisterDeviceInputEventTrie(DeviceId deviceId, InputEventTrie&& inputEventTrie);

    bool UpdateDeviceInputEventChain(DeviceId deviceId, const std::vector<InputEvent>& inputEvents);

    bool RemoveDeviceOutdatedRelativeInputs(DeviceId deviceId);

    void ExecuteDeviceChains(DeviceId deviceId);

    void StopExecutingDeviceChains(DeviceId deviceId);

    void Emit(DeviceId deviceId, std::vector<InputEvent>&& inputEvents);

    std::weak_ptr<std::function<void()>> SubscribeToDeviceRegisterInputEvent(DeviceId deviceId, std::function<void()>&& action);

    void UnsubscribeToDeviceRegisterInputEvent(DeviceId deviceId);

    std::weak_ptr<std::function<void()>> SubscribeToTriggerKeyHoldCommand(std::function<void()>&& action);

    void UnsubscribeToTriggerKeyHoldCommand(std::weak_ptr<std::function<void()>>&& action);

    void RemoveVirtualDevice(DeviceId deviceId);

    void RemoveVirtualDevices();

    void StopTriggering();

private:

    DevicesManager() = default;

    void TriggerHoldCommands();

    std::unordered_map<DeviceId, DeviceWrapper> _devicesWrapper;

    NotificationBus<DeviceId> _onDeviceExecuteChain;

    TriggerBus _triggerKeyHoldCommandEvent;

    std::atomic<bool> _shouldKeepTriggering {true};

    std::unordered_map<DeviceId, std::mutex> _devicesMutex;
};