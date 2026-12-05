#pragma once
#include "DeviceUsings.h"

class InputEventTrie;
struct InputEvent;

class WindowsVirtualDevice
{
public:

    WindowsVirtualDevice() = default;

    WindowsVirtualDevice(const WindowsVirtualDevice& other) = delete;
    WindowsVirtualDevice& operator=(const WindowsVirtualDevice& other) = delete;
    WindowsVirtualDevice(WindowsVirtualDevice&& other) noexcept;
    WindowsVirtualDevice& operator=(WindowsVirtualDevice&& other) = delete;

    ~WindowsVirtualDevice();

    void Emit(const InputEvent& inputEvent);

    void Synchronize();

    void Destroy();

private:

};
