#pragma once

struct InputEvent;

class LinuxVirtualDevice
{
public:

    LinuxVirtualDevice(int writeFile);

    LinuxVirtualDevice(const LinuxVirtualDevice& other) = delete;
    LinuxVirtualDevice& operator=(const LinuxVirtualDevice& other) = delete;

    LinuxVirtualDevice(LinuxVirtualDevice&& other) noexcept;
    LinuxVirtualDevice& operator=(LinuxVirtualDevice&& other) = delete;

    ~LinuxVirtualDevice();

    void Emit(const InputEvent& inputEvent) const;

    void Synchronize() const;

    void Destroy() const;

private:

    const int _writeFile;
};
