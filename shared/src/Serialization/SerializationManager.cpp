#include "Serialization/SerializationManager.h"

#include <filesystem>

#define SERIALIZATION_PATH "serialization/data.bin"

std::unique_ptr<SerializationManager> SerializationManager::_serializationManagerInstance {nullptr};

SerializationManager::SerializationManager()
{
}

SerializationManager& SerializationManager::GetInstance()
{
    if (_serializationManagerInstance == nullptr)
    {
        _serializationManagerInstance.reset(new SerializationManager());
    }

    return *_serializationManagerInstance;
}

#pragma region Serialization

void SerializationManager::SerializeDevices(Devices devices)
{
    const std::filesystem::path resourceDir {RESOURCE_DIR};

    const std::filesystem::path path {resourceDir / SERIALIZATION_PATH};

    std::ofstream file {path, std::ios::binary};

    if (!file.is_open())
    {
        throw "Failed to open file to write";
    }

    SerializePrimitiveType<size_t>(devices.devicesProfiles.size(), file);

    for (auto&& [deviceName, deviceProfiles] : devices.devicesProfiles)
    {
        if (deviceProfiles.profiles.empty())
        {
            continue;
        }

        SerializeString(deviceName, file);

        SerializeDeviceProfiles(deviceProfiles, file);
    }

    file.close();
}

void SerializationManager::SerializeDeviceProfiles(DeviceProfiles deviceProfiles, std::ofstream& file)
{
    SerializePrimitiveType<size_t>(deviceProfiles.profiles.size(),file);

    for (auto&& profile : deviceProfiles.profiles)
    {
        SerializeProfile(profile, file);
    }
}

void SerializationManager::SerializeProfile(Profile profile, std::ofstream& file)
{
    SerializeString(profile.name, file);
    SerializePrimitiveType<bool>(profile.isCurrentProfile, file);
    SerializePrimitiveType<size_t>(profile.chains.size(), file);

    for (auto&& profileChain : profile.chains)
    {
        SerializeProfileChain(profileChain, file);
    }
}

void SerializationManager::SerializeProfileChain(ProfileChain profileChain, std::ofstream& file)
{
    SerializePrimitiveType<size_t>(profileChain.codeValueChain.size(), file);

    for (auto&& codeValue : profileChain.codeValueChain)
    {
        SerializeCodeValue(codeValue, file);
    }

    SerializePrimitiveType<CommandType>(profileChain.commandType, file);

    if (profileChain.commandType != CommandType::EMIT_INPUT)
    {
        return;
    }

    SerializeEmitInputEventCommand(profileChain.inputEvents, file);
}

void SerializationManager::SerializeCodeValue(CodeValue codeValue, std::ofstream& file)
{
    SerializePrimitiveType<Code>(codeValue.code, file);
    SerializePrimitiveType<int>(codeValue.value, file);
}

void SerializationManager::SerializeEmitInputEventCommand(std::vector<InputEvent> inputEvents, std::ofstream& file)
{
    SerializePrimitiveType<size_t>(inputEvents.size(), file);

    for (auto&& inputEvent : inputEvents)
    {
        SerializeInputEvent(inputEvent, file);
    }
}

void SerializationManager::SerializeInputEvent(InputEvent inputEvent, std::ofstream& file)
{
    SerializePrimitiveType<unsigned short>(inputEvent.type, file);
    SerializePrimitiveType<Code>(inputEvent.code, file);
    SerializePrimitiveType<int>(inputEvent.value, file);
}

void SerializationManager::SerializeString(const std::string& string, std::ofstream& file)
{
    const size_t stringLength {string.length()};

    file.write(reinterpret_cast<const char*>(&stringLength), sizeof(size_t));
    file.write(string.data(), stringLength);
}

#pragma endregion

#pragma region Deserialization

Devices SerializationManager::DeserializeDevices()
{
    const std::filesystem::path resourceDir {RESOURCE_DIR};

    const std::filesystem::path path {resourceDir / SERIALIZATION_PATH};

    std::ifstream file {path, std::ios::binary};

    if (!file.is_open())
    {
        return {};
    }

    Devices devices{};

    size_t devicesCount {DeserializePrimitiveType<size_t>(file)};

    for (size_t i{0}; i < devicesCount; ++i)
    {
        devices.devicesProfiles.emplace(DeserializeString(file), DeserializeDeviceProfiles(file));
    }

    file.close();

    return devices;
}

DeviceProfiles SerializationManager::DeserializeDeviceProfiles(std::ifstream& file)
{
    std::vector<Profile> profiles(DeserializePrimitiveType<size_t>(file));

    for (size_t i{0}; i < profiles.size(); ++i)
    {
        profiles.at(i) = DeserializeProfile(file);
    }

    DeviceProfiles deviceProfiles{
        .profiles = std::move(profiles)
    };

    return deviceProfiles;
}

Profile SerializationManager::DeserializeProfile(std::ifstream& file)
{
    std::string name {DeserializeString(file)};
    bool isCurrentProfile {DeserializePrimitiveType<bool>(file)};
    std::vector<ProfileChain> profileChains(DeserializePrimitiveType<size_t>(file));

    for (size_t i{0}; i < profileChains.size(); ++i)
    {
        profileChains.at(i) = DeserializeProfileChain(file);
    }

    Profile profile{
        .name = std::move(name),
        .isCurrentProfile = std::move(isCurrentProfile),
        .chains = std::move(profileChains)
    };

    return profile;
}

ProfileChain SerializationManager::DeserializeProfileChain(std::ifstream& file)
{
    std::vector<CodeValue> codeValueChain {DeserializeCodeValueChain(file)};

    CommandType commandType {DeserializePrimitiveType<CommandType>(file)};

    std::vector<InputEvent> inputEvents;

    if (commandType == CommandType::EMIT_INPUT)
    {
        inputEvents = DeserializeEmitInputEventCommand(file);
    }

    ProfileChain profileChain{
        .codeValueChain = std::move(codeValueChain),
        .commandType = std::move(commandType),
        .inputEvents = std::move(inputEvents)
    };

    return profileChain;
}

std::vector<CodeValue> SerializationManager::DeserializeCodeValueChain(std::ifstream& file)
{
    std::vector<CodeValue> codeValueChain(DeserializePrimitiveType<size_t>(file));

    for (size_t i{0}; i < codeValueChain.size(); ++i)
    {
        codeValueChain.at(i) = (DeserializeCodeValue(file));
    }

    return codeValueChain;
}

CodeValue SerializationManager::DeserializeCodeValue(std::ifstream& file)
{
    return {DeserializePrimitiveType<Code>(file), DeserializePrimitiveType<int>(file)};
}

std::vector<InputEvent> SerializationManager::DeserializeEmitInputEventCommand(std::ifstream& file)
{
    std::vector<InputEvent> inputEvents(DeserializePrimitiveType<size_t>(file));

    for (size_t i{0}; i < inputEvents.size(); ++i)
    {
        inputEvents.at(i) = DeserializeInputEvent(file);
    }

    return inputEvents;
}

InputEvent SerializationManager::DeserializeInputEvent(std::ifstream& file)
{
    return {DeserializePrimitiveType<uint8_t>(file),
        DeserializePrimitiveType<Code>(file),
        DeserializePrimitiveType<int>(file)};
}

std::string SerializationManager::DeserializeString(std::ifstream& file)
{
    size_t stringLength {0};
    file.read(reinterpret_cast<char*>(&stringLength), sizeof(size_t));

    std::string string(stringLength, '\0');
    file.read(string.data(), stringLength);

    return string;
}

#pragma endregion