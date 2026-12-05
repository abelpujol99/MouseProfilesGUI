#include "Device/VirtualDevice/WindowsVirtualDevice.h"

WindowsVirtualDevice::WindowsVirtualDevice(WindowsVirtualDevice&& other) noexcept
{}

WindowsVirtualDevice::~WindowsVirtualDevice()
{
    Destroy();
}

void WindowsVirtualDevice::Emit(const InputEvent& inputEvent)
{

}

void WindowsVirtualDevice::Synchronize()
{

}

void WindowsVirtualDevice::Destroy()
{

}
