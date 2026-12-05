#include "Managers/DevicesManager.h"

#include <ranges>
#include <linux/input.h>
#include <linux/uinput.h>

#include "TimeDefines.h"
#include "Command/Macro.h"
#include "Command/ShutdownApplication.h"
#include "Factory/VirtualDeviceFactory.h"
#include "Device/VirtualDeviceData.h"
#include "Event/CodeValueChain.h"
#include "Input/InputChain/InputChainStateCommands.h"

DevicesManager::~DevicesManager() noexcept
{
    RemoveVirtualDevices();
}

DevicesManager& DevicesManager::GetInstance()
{
    static DevicesManager _devicesManagerInstance;

    return _devicesManagerInstance;
}

void DevicesManager::Start()
{
    InputEventTrie inputEventTrie;

    std::vector<CodeValue> copyChain;
    copyChain.emplace_back(BTN_SIDE, 1);
    copyChain.emplace_back(BTN_RIGHT, 1);

    std::vector<InputEvent> copyChainPressInputEvents;
    copyChainPressInputEvents.emplace_back(EV_KEY, BTN_SIDE, 0);
    copyChainPressInputEvents.emplace_back(EV_KEY, KEY_LEFTCTRL, 1);
    copyChainPressInputEvents.emplace_back(EV_KEY, KEY_C, 1);
    copyChainPressInputEvents.emplace_back(EV_KEY, KEY_C, 0);
    copyChainPressInputEvents.emplace_back(EV_KEY, KEY_LEFTCTRL, 0);

    std::vector<InputEvent> copyChainHoldInputEvents;
    copyChainHoldInputEvents.emplace_back(EV_KEY, KEY_LEFTCTRL, 1);
    copyChainHoldInputEvents.emplace_back(EV_KEY, KEY_C, 1);
    copyChainHoldInputEvents.emplace_back(EV_KEY, KEY_C, 0);
    copyChainHoldInputEvents.emplace_back(EV_KEY, KEY_LEFTCTRL, 0);

    std::unique_ptr<InputHandler> copyHandler{std::make_unique<InputHandler>(std::make_unique<InputCommands>(InputChainStateCommands{
        std::make_unique<Macro>(std::move(copyChainPressInputEvents)),
        std::make_unique<HoldCommand>(std::make_unique<Macro>(std::move(copyChainHoldInputEvents)), Duration(500), Duration(20)),
        nullptr
    }))};

    inputEventTrie.AddChain(std::move(copyChain), std::move(copyHandler));

    std::vector<CodeValue> pasteChain;
    pasteChain.emplace_back(BTN_SIDE, 1);
    pasteChain.emplace_back(BTN_LEFT, 1);

    std::vector<InputEvent> pasteChainPressInputEvents;
    pasteChainPressInputEvents.emplace_back(EV_KEY, BTN_SIDE, 0);
    pasteChainPressInputEvents.emplace_back(EV_KEY, KEY_LEFTCTRL, 1);
    pasteChainPressInputEvents.emplace_back(EV_KEY, KEY_V, 1);
    pasteChainPressInputEvents.emplace_back(EV_KEY, KEY_V, 0);
    pasteChainPressInputEvents.emplace_back(EV_KEY, KEY_LEFTCTRL, 0);

    std::vector<InputEvent> pasteChainHoldInputEvents;
    pasteChainHoldInputEvents.emplace_back(EV_KEY, KEY_LEFTCTRL, 1);
    pasteChainHoldInputEvents.emplace_back(EV_KEY, KEY_V, 1);
    pasteChainHoldInputEvents.emplace_back(EV_KEY, KEY_V, 0);
    pasteChainHoldInputEvents.emplace_back(EV_KEY, KEY_LEFTCTRL, 0);

    std::unique_ptr<InputHandler> pasteHandler{std::make_unique<InputHandler>(std::make_unique<InputCommands>(InputChainStateCommands{
        std::make_unique<Macro>(std::move(pasteChainPressInputEvents)),
        std::make_unique<HoldCommand>(std::make_unique<Macro>(std::move(pasteChainHoldInputEvents)), Duration(500), Duration(20)),
        nullptr
    }))};

    inputEventTrie.AddChain(std::move(pasteChain), std::move(pasteHandler));

    std::vector<CodeValue> goBackChain;
    goBackChain.emplace_back(REL_HWHEEL, -1);
    goBackChain.emplace_back(REL_HWHEEL_HI_RES, -120);

    std::vector<InputEvent> goBackChainPressInputEvents;
    goBackChainPressInputEvents.emplace_back(EV_KEY, KEY_LEFTALT, 1);
    goBackChainPressInputEvents.emplace_back(EV_KEY, KEY_LEFT, 1);
    goBackChainPressInputEvents.emplace_back(EV_KEY, KEY_LEFT, 0);
    goBackChainPressInputEvents.emplace_back(EV_KEY, KEY_LEFTALT, 0);

    std::vector<InputEvent> goBackChainHoldInputEvents;
    goBackChainHoldInputEvents.emplace_back(EV_KEY, KEY_LEFTALT, 1);
    goBackChainHoldInputEvents.emplace_back(EV_KEY, KEY_LEFT, 1);
    goBackChainHoldInputEvents.emplace_back(EV_KEY, KEY_LEFT, 0);
    goBackChainHoldInputEvents.emplace_back(EV_KEY, KEY_LEFTALT, 0);

    std::unique_ptr<InputHandler> goBackHandler{std::make_unique<InputHandler>(std::make_unique<InputCommands>(InputChainStateCommands{
        std::make_unique<Macro>(std::move(goBackChainPressInputEvents)),
        std::make_unique<HoldCommand>(std::make_unique<Macro>(std::move(goBackChainHoldInputEvents)), Duration(500), Duration(20)),
        nullptr
    }))};

    inputEventTrie.AddChain(std::move(goBackChain), std::move(goBackHandler));

    std::vector<CodeValue> goForwardChain;
    goForwardChain.emplace_back(REL_HWHEEL, 1);
    goForwardChain.emplace_back(REL_HWHEEL_HI_RES, 120);

    std::vector<InputEvent> goForwardChainPressInputEvents;
    goForwardChainPressInputEvents.emplace_back(EV_KEY, KEY_LEFTALT, 1);
    goForwardChainPressInputEvents.emplace_back(EV_KEY, KEY_RIGHT, 1);
    goForwardChainPressInputEvents.emplace_back(EV_KEY, KEY_RIGHT, 0);
    goForwardChainPressInputEvents.emplace_back(EV_KEY, KEY_LEFTALT, 0);

    std::vector<InputEvent> goForwardChainHoldInputEvents;
    goForwardChainHoldInputEvents.emplace_back(EV_KEY, KEY_LEFTALT, 1);
    goForwardChainHoldInputEvents.emplace_back(EV_KEY, KEY_RIGHT, 1);
    goForwardChainHoldInputEvents.emplace_back(EV_KEY, KEY_RIGHT, 0);
    goForwardChainHoldInputEvents.emplace_back(EV_KEY, KEY_LEFTALT, 0);

    std::unique_ptr<InputHandler> goForwardHandler{std::make_unique<InputHandler>(std::make_unique<InputCommands>(InputChainStateCommands{
        std::make_unique<Macro>(std::move(goForwardChainPressInputEvents)),
        std::make_unique<HoldCommand>(std::make_unique<Macro>(std::move(goForwardChainHoldInputEvents)), Duration(500), Duration(20))
    }))};

    inputEventTrie.AddChain(std::move(goForwardChain), std::move(goForwardHandler));

    std::vector<CodeValue> leftMetaChain;
    leftMetaChain.emplace_back(BTN_EXTRA, 1);

    std::vector<InputEvent> leftMetaChainPressInputEvents;
    leftMetaChainPressInputEvents.emplace_back(EV_KEY, KEY_LEFTMETA, 1);

    std::vector<InputEvent> leftMetaChainReleaseInputEvents;
    leftMetaChainReleaseInputEvents.emplace_back(EV_KEY, KEY_LEFTMETA, 0);

    std::unique_ptr<InputHandler> leftMetaHandler {std::make_unique<InputHandler>(std::make_unique<InputCommands>(InputChainStateCommands{
        std::make_unique<Macro>(std::move(leftMetaChainPressInputEvents)),
        nullptr,
        std::make_unique<Macro>(std::move(leftMetaChainReleaseInputEvents))
    }))};

    inputEventTrie.AddChain(std::move(leftMetaChain), std::move(leftMetaHandler));

    std::vector<CodeValue> testChain1;
    testChain1.emplace_back(REL_HWHEEL, -1);
    testChain1.emplace_back(REL_HWHEEL_HI_RES, -120);
    testChain1.emplace_back(BTN_SIDE, 1);

    std::vector<InputEvent> testChainPressInputEvents1;
    testChainPressInputEvents1.emplace_back(EV_KEY, BTN_EXTRA, 0);
    testChainPressInputEvents1.emplace_back(EV_KEY, KEY_1, 1);
    testChainPressInputEvents1.emplace_back(EV_KEY, KEY_1, 0);

    std::vector<InputEvent> testChainHoldInputEvents1;
    testChainHoldInputEvents1.emplace_back(EV_KEY, KEY_1, 1);
    testChainHoldInputEvents1.emplace_back(EV_KEY, KEY_1, 0);

    std::unique_ptr<InputHandler> testHandler1 {std::make_unique<InputHandler>(std::make_unique<InputCommands>(InputChainStateCommands{
        std::make_unique<Macro>(std::move(testChainPressInputEvents1)),
        std::make_unique<HoldCommand>(std::make_unique<Macro>(std::move(testChainHoldInputEvents1)), Duration(500), Duration(20)),
        nullptr
    }))};

    inputEventTrie.AddChain(std::move(testChain1), std::move(testHandler1));

    std::vector<CodeValue> testChain2;
    testChain2.emplace_back(BTN_EXTRA, 1);
    testChain2.emplace_back(BTN_RIGHT, 1);

    std::vector<InputEvent> testChainPressInputEvents2;
    testChainPressInputEvents2.emplace_back(EV_KEY, BTN_EXTRA, 0);
    testChainPressInputEvents2.emplace_back(EV_KEY, KEY_2, 1);
    testChainPressInputEvents2.emplace_back(EV_KEY, KEY_2, 0);

    std::vector<InputEvent> testChainHoldInputEvents2;
    testChainHoldInputEvents2.emplace_back(EV_KEY, KEY_2, 1);
    testChainHoldInputEvents2.emplace_back(EV_KEY, KEY_2, 0);

    std::unique_ptr<InputHandler> testHandler2 {std::make_unique<InputHandler>(std::make_unique<InputCommands>(InputChainStateCommands{
        std::make_unique<Macro>(std::move(testChainPressInputEvents2)),
        std::make_unique<HoldCommand>(std::make_unique<Macro>(std::move(testChainHoldInputEvents2)), Duration(500), Duration(20)),
        nullptr
    }))};

    inputEventTrie.AddChain(std::move(testChain2), std::move(testHandler2));

    std::unordered_set<int> inputEvs;

    inputEvs.emplace(EV_SYN);
    inputEvs.emplace(EV_KEY);
    inputEvs.emplace(EV_REL);
    inputEvs.emplace(EV_SYN);

    std::unordered_set<int> inputEvKeys;

    inputEvKeys.emplace(KEY_1);
    inputEvKeys.emplace(KEY_2);
    inputEvKeys.emplace(KEY_3);
    inputEvKeys.emplace(KEY_LEFTCTRL);
    inputEvKeys.emplace(KEY_LEFTMETA);
    inputEvKeys.emplace(KEY_C);
    inputEvKeys.emplace(KEY_V);
    inputEvKeys.emplace(KEY_LEFTALT);
    inputEvKeys.emplace(KEY_LEFT);
    inputEvKeys.emplace(KEY_RIGHT);

    inputEvKeys.emplace(BTN_LEFT);
    inputEvKeys.emplace(BTN_RIGHT);
    inputEvKeys.emplace(BTN_MIDDLE);
    inputEvKeys.emplace(BTN_SIDE);
    inputEvKeys.emplace(BTN_EXTRA);

    std::unordered_set<int> inputEvRels;

    inputEvRels.emplace(REL_X);
    inputEvRels.emplace(REL_Y);
    inputEvRels.emplace(REL_HWHEEL);
    inputEvRels.emplace(REL_WHEEL);
    inputEvRels.emplace(REL_WHEEL_HI_RES);
    inputEvRels.emplace(REL_HWHEEL_HI_RES);

    std::unordered_set<int> inputEvMsc;
    inputEvMsc.emplace(MSC_SCAN);

    uinput_setup usetup {};
    snprintf(usetup.name, UINPUT_MAX_NAME_SIZE, "Virtual Mouse");
    usetup.id.bustype = BUS_USB;
    usetup.id.vendor = 0x1b1c;
    usetup.id.product = 0x1b2d;

    std::unordered_map<unsigned long, std::unordered_set<int>> deviceCapableInputs;

    deviceCapableInputs.try_emplace(UI_SET_EVBIT, std::move(inputEvs));

    deviceCapableInputs.try_emplace(UI_SET_KEYBIT, std::move(inputEvKeys));

    deviceCapableInputs.try_emplace(UI_SET_RELBIT, std::move(inputEvRels));

    deviceCapableInputs.try_emplace(UI_SET_MSCBIT, std::move(inputEvMsc));

    CreateVirtualDeviceWrapper(10, VirtualDeviceData{std::move(deviceCapableInputs), usetup}, {"/dev/input/by-path/pci-0000:13:00.4-usbv2-0:1:1.0-event-mouse"});

    RegisterDeviceInputEventTrie(10, std::move(inputEventTrie));
}

void DevicesManager::Loop()
{
    while (_shouldKeepTriggering.load())
    {
        _triggerKeyHoldCommandEvent.Trigger();

        std::this_thread::sleep_for(Duration(THREAD_SLEEP_MILLIS));
    }
}

void DevicesManager::CreateVirtualDeviceWrapper(DeviceId deviceId, VirtualDeviceData&& virtualDeviceData,
    PlatformListenerData&& platformListenerData)
{
    _devicesWrapper.try_emplace(deviceId, deviceId, std::move(virtualDeviceData));
    _devicesMutex.try_emplace(deviceId);
    _devicesWrapper.at(deviceId).Start(deviceId, std::move(platformListenerData));
}

void DevicesManager::RegisterDeviceInputEventTrie(DeviceId deviceId, InputEventTrie&& inputEventTrie)
{
    _devicesWrapper.at(deviceId).GetPlatformChainsHandler().RegisterInputEventTrie(std::move(inputEventTrie));
}

bool DevicesManager::UpdateDeviceInputEventChain(DeviceId deviceId, const std::vector<InputEvent>& inputEvents)
{
    ChainsHandler& chainsHandler {_devicesWrapper.at(deviceId).GetPlatformChainsHandler()};

    bool needToExecute {false};

    std::mutex& deviceMutex {_devicesMutex.at(deviceId)};

    deviceMutex.lock();
    for (auto&& inputEvent : inputEvents)
    {
        needToExecute |= chainsHandler.HandleInputEvent(std::move(inputEvent));
    }
    deviceMutex.unlock();

    if (needToExecute)
    {
        _onDeviceExecuteChain.TriggerNotification(deviceId);
    }

    return needToExecute;
}

bool DevicesManager::RemoveDeviceOutdatedRelativeInputs(DeviceId deviceId)
{
    std::mutex& deviceMutex {_devicesMutex.at(deviceId)};

    bool hasChainChanged{false};

    ChainsHandler& chainsHandler {_devicesWrapper.at(deviceId).GetPlatformChainsHandler()};

    deviceMutex.lock();

    hasChainChanged = chainsHandler.RemoveOutdatedRelativeInputs();

    deviceMutex.unlock();

    return hasChainChanged;
}

void DevicesManager::ExecuteDeviceChains(DeviceId deviceId)
{
    _devicesWrapper.at(deviceId).GetPlatformChainsHandler().ExecuteChains(deviceId);
}

void DevicesManager::StopExecutingDeviceChains(DeviceId deviceId)
{
    _devicesWrapper.at(deviceId).GetPlatformChainsHandler().StopExecutingChains(deviceId);
}

void DevicesManager::Emit(DeviceId deviceId, std::vector<InputEvent>&& inputEvents)
{
    PlatformVirtualDevice& virtualDevice {_devicesWrapper.at(deviceId).GetVirtualDevice()};

    for (const auto& inputEvent : inputEvents)
    {
        virtualDevice.Emit(inputEvent);
    }

    virtualDevice.Synchronize();
}

std::weak_ptr<std::function<void()>> DevicesManager::SubscribeToDeviceRegisterInputEvent(DeviceId deviceId, std::function<void()>&& action)
{
    _onDeviceExecuteChain.AddEntry(deviceId);
    return _onDeviceExecuteChain.Subscribe(deviceId, std::move(action));
}

void DevicesManager::UnsubscribeToDeviceRegisterInputEvent(DeviceId deviceId)
{
    _onDeviceExecuteChain.UnsubscribeAllNotification(deviceId);
    _onDeviceExecuteChain.RemoveEntry(deviceId);
}

std::weak_ptr<std::function<void()>> DevicesManager::SubscribeToTriggerKeyHoldCommand(std::function<void()>&& action)
{
    return _triggerKeyHoldCommandEvent.Subscribe(std::move(action));
}

void DevicesManager::UnsubscribeToTriggerKeyHoldCommand(std::weak_ptr<std::function<void()>>&& action)
{
    _triggerKeyHoldCommandEvent.Unsubscribe(std::move(action));
}

void DevicesManager::TriggerHoldCommands()
{
    _triggerKeyHoldCommandEvent.Trigger();
}

void DevicesManager::StopTriggering()
{
    _shouldKeepTriggering.store(false);
}

void DevicesManager::RemoveVirtualDevice(DeviceId deviceId)
{
    _devicesWrapper.erase(deviceId);
}

void DevicesManager::RemoveVirtualDevices()
{
    for (const auto& deviceId : _devicesWrapper | std::views::keys)
    {
        _devicesWrapper.erase(deviceId);
    }
}