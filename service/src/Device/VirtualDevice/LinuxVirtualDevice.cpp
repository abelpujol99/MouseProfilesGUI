#include "Device/VirtualDevice/LinuxVirtualDevice.h"

#include <unistd.h>
#include <linux/uinput.h>

#include "Event/InputEvent.h"


LinuxVirtualDevice::LinuxVirtualDevice(int writeFile) : _writeFile(writeFile)
{}

LinuxVirtualDevice::LinuxVirtualDevice(LinuxVirtualDevice&& other) noexcept :
    _writeFile(std::move(other._writeFile))
{}

LinuxVirtualDevice::~LinuxVirtualDevice()
{
    Destroy();
}

void LinuxVirtualDevice::Emit(const InputEvent& inputEvent) const
{
    input_event event{};

    event.type = inputEvent.type;
    event.code = inputEvent.code;
    event.value = inputEvent.value;

    gettimeofday(&event.time, nullptr);

    write(_writeFile, &event, sizeof(event));
}

void LinuxVirtualDevice::Synchronize() const
{
    Emit({SystemClock::now(), EV_SYN, SYN_REPORT, 0});
}

void LinuxVirtualDevice::Destroy() const
{
    ioctl(_writeFile, UI_DEV_DESTROY);
    close(_writeFile);
}