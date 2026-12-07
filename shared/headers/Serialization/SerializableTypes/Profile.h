#pragma once
#include <string>

#include "Serialization/SerializableTypes/ProfileChain.h"

struct Profile
{
    std::string name;
    bool isCurrentProfile;
    std::vector<ProfileChain> chains;
};