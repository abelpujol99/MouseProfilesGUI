#include "MVP/Model/ServiceModel.h"

#include <linux/input-event-codes.h>

#include "Strategies/ReadDevicesStrategy/ReadLinuxDevices.h"

ServiceModel::ServiceModel() : _readDevices(std::make_unique<ReadLinuxDevices>())
{}

void ServiceModel::RefreshDevicesList()
{
    _devices.SendValue(_readDevices->ReturnDevices());
}

void ServiceModel::RetrieveDeviceProfiles(std::string deviceName)
{
    //TODO RETRIEVE PROFILES FROM GIVEN DEVICE

    std::vector<CodeValue> codeValueChain{{BTN_EXTRA, 1}, {BTN_LEFT, 1}};

    //codeValueChain

    std::vector<InputEvent> inputEvents{{0, 256, 1}};

    ProfileChain profileChain{
        .codeValueChain = std::move(codeValueChain),
        .commandType = CommandType::EMIT_INPUT,
        .inputEvents = std::move(inputEvents)
    };

    const Profile profile
    {
        .name = "Profile 1",
        .isCurrentProfile = false,
        .chains = {std::move(profileChain)}
    };

    _deviceProfiles.profiles.push_back(profile);

    _deviceProfilesEvent.SendValue(_deviceProfiles);
}

void ServiceModel::AddProfile(Profile&& profile)
{
    _deviceProfiles.profiles.push_back(std::move(profile));

    _deviceProfilesEvent.SendValue(_deviceProfiles);
}

void ServiceModel::RefreshProfile(uint8_t profileIndex)
{
    _profileEvent.SendValue(_deviceProfiles.profiles.at(profileIndex));

    _profileNameEvent.SendValue(_deviceProfiles.profiles.at(profileIndex).name);
}

void ServiceModel::AddProfileChain(uint8_t profileIndex, ProfileChain&& profileChain)
{
    Profile& profile {_deviceProfiles.profiles.at(profileIndex)};

    profile.chains.push_back(std::move(profileChain));

    _profileEvent.SendValue(profile);
}

std::function<void(std::vector<DeviceInfo>)>* ServiceModel::SubscribeToDevices(
    std::function<void(std::vector<DeviceInfo>)>&& action)
{
    return _devices.Subscribe(std::move(action));
}

void ServiceModel::UnsubscribeFromDevices(std::function<void(std::vector<DeviceInfo>)>*&& action)
{
    _devices.Unsubscribe(std::move(action));
}

std::function<void(DeviceProfiles)>* ServiceModel::SubscribeToDeviceProfiles(
    std::function<void(DeviceProfiles)>&& action)
{
    return _deviceProfilesEvent.Subscribe(std::move(action));
}

void ServiceModel::UnsubscribeFromDeviceProfiles(std::function<void(DeviceProfiles)>*&& action)
{
    _deviceProfilesEvent.Unsubscribe(std::move(action));
}

std::function<void(Profile)>* ServiceModel::SubscribeToProfile(std::function<void(Profile)>&& action)
{
    return _profileEvent.Subscribe(std::move(action));
}

void ServiceModel::UnsubscribeFromProfile(std::function<void(Profile)>*&& action)
{
    _profileEvent.Unsubscribe(std::move(action));
}

std::function<void(std::string)>* ServiceModel::SubscribeToProfileName(
    std::function<void(std::string)>&& action)
{
    return _profileNameEvent.Subscribe(std::move(action));
}

void ServiceModel::UnsubscribeFromProfileName(std::function<void(std::string)>*&& action)
{
    _profileNameEvent.Unsubscribe(std::move(action));
}

std::function<void(ProfileChain)>* ServiceModel::SubscribeToProfileChain(
    std::function<void(ProfileChain)>&& action)
{
    return _profileChainEvent.Subscribe(std::move(action));
}

void ServiceModel::UnsubscribeFromProfileChain(std::function<void(ProfileChain)>*&& action)
{
    _profileChainEvent.Unsubscribe(std::move(action));
}