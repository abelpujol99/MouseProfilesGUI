#pragma once

#ifdef __linux__
#include "Device/VirtualDevice/LinuxVirtualDevice.h"
#include "Device/Listener/LinuxListener.h"

    using PlatformVirtualDevice = LinuxVirtualDevice;
    using PlatformListener = LinuxListener;
    using PlatformListenerData = std::string;
#elif defined(__WIN32)
#include "Device/VirtualDevice/WindowsVirtualDevice.h"
#include "Device/Listener/WindowsListener.h"
#include "Device/Emitter/WindowsEmitter.h"

    using PlatformVirtualDevice = WindowsVirtualDevice;
    using PlatformListener = WindowsListener;
    using PlatformListenerData;
#endif