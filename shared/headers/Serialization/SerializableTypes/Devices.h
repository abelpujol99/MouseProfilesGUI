#pragma once

#include <unordered_map>
#include "Serialization/SerializableTypes/DeviceProfiles.h"

struct Devices
{
    std::unordered_map<std::string, DeviceProfiles> devicesProfiles;
};