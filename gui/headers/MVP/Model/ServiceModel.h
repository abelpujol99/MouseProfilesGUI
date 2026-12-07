#pragma once

#include "Serialization/SerializableTypes/DeviceProfiles.h"
#include "Strategies/ReadDevicesStrategy/IReadDevicesStrategy.h"
#include "Utilities/Event/SingleEventBus.h"
#include "Utilities/Structs/DeviceInfo.h"

class ServiceModel
{
public:

    ServiceModel();

    void RefreshDevicesList();

    void RetrieveDeviceProfiles(std::string deviceName);

    void AddProfile(Profile&& profile);

    void RefreshProfile(uint8_t profileIndex);

    void AddProfileChain(uint8_t profileIndex, ProfileChain&& profileChain);

    std::function<void(std::vector<DeviceInfo>)>* SubscribeToDevices(std::function<void(std::vector<DeviceInfo>)>&& action);
    void UnsubscribeFromDevices(std::function<void(std::vector<DeviceInfo>)>*&& action);

    std::function<void(DeviceProfiles)>* SubscribeToDeviceProfiles(std::function<void(DeviceProfiles)>&& action);
    void UnsubscribeFromDeviceProfiles(std::function<void(DeviceProfiles)>*&& action);

    std::function<void(Profile)>* SubscribeToProfile(std::function<void(Profile)>&& action);
    void UnsubscribeFromProfile(std::function<void(Profile)>*&& action);

    std::function<void(std::string)>* SubscribeToProfileName(std::function<void(std::string)>&& action);
    void UnsubscribeFromProfileName(std::function<void(std::string)>*&& action);

    std::function<void(ProfileChain)>* SubscribeToProfileChain(std::function<void(ProfileChain)>&& action);
    void UnsubscribeFromProfileChain(std::function<void(ProfileChain)>*&& action);


private:

    std::unique_ptr<IReadDevicesStrategy> _readDevices;

    SingleEventBus<std::vector<DeviceInfo>> _devices;

    DeviceProfiles _deviceProfiles;

    SingleEventBus<DeviceProfiles> _deviceProfilesEvent;

    SingleEventBus<Profile> _profileEvent;

    SingleEventBus<std::string> _profileNameEvent;

    SingleEventBus<ProfileChain> _profileChainEvent;
};