#pragma once

#ifdef __linux__
#include <linux/uinput.h>

    using PlatformDeviceData = uinput_setup;

#elif defined(__WIN32)

    using PlatformDeviceData; //TODO WINDOWS

#endif