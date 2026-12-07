#pragma once

#include <memory>
#include <fstream>

#include "SerializableTypes/Devices.h"

class SerializationManager
{
public:

    ~SerializationManager() = default;

    SerializationManager(const SerializationManager& other) = delete;
    SerializationManager& operator=(const SerializationManager& other) = delete;
    SerializationManager(SerializationManager&& other) = delete;
    SerializationManager& operator=(SerializationManager&& other) = delete;

    static SerializationManager& GetInstance();

    void SerializeDevices(Devices devices);

    [[nodiscard]] Devices DeserializeDevices();

private:

    SerializationManager();

#pragma region Serialization

    void SerializeDeviceProfiles(DeviceProfiles deviceProfiles, std::ofstream& file);

    void SerializeProfile(Profile profile, std::ofstream& file);

    void SerializeProfileChain(ProfileChain profileChain, std::ofstream& file);

    void SerializeCodeValue(CodeValue codeValue, std::ofstream& file);

    void SerializeEmitInputEventCommand(std::vector<InputEvent> inputEvents, std::ofstream& file);

    void SerializeInputEvent(InputEvent inputEvent, std::ofstream& file);

    void SerializeString(const std::string& string, std::ofstream& file);

    template<typename T>
    void SerializePrimitiveType(const T& value, std::ofstream& file);

#pragma endregion

#pragma region Deserialization

    [[nodiscard]] DeviceProfiles DeserializeDeviceProfiles(std::ifstream& file);

    [[nodiscard]] Profile DeserializeProfile(std::ifstream& file);

    [[nodiscard]] ProfileChain DeserializeProfileChain(std::ifstream& file);

    [[nodiscard]] std::vector<CodeValue> DeserializeCodeValueChain(std::ifstream& file);

    [[nodiscard]] CodeValue DeserializeCodeValue(std::ifstream& file);

    [[nodiscard]] std::vector<InputEvent> DeserializeEmitInputEventCommand(std::ifstream& file);

    [[nodiscard]] InputEvent DeserializeInputEvent(std::ifstream& file);

    [[nodiscard]] std::string DeserializeString(std::ifstream& file);

    template<typename T>
    T DeserializePrimitiveType(std::ifstream& file);

#pragma endregion

    static std::unique_ptr<SerializationManager> _serializationManagerInstance;
};

template <typename T>
void SerializationManager::SerializePrimitiveType(const T& value, std::ofstream& file)
{
    static_assert(std::is_trivially_copyable_v<T>, "T must be trivially copyable");
    file.write(reinterpret_cast<const char*>(&value), sizeof(T));
}

template <typename T>
T SerializationManager::DeserializePrimitiveType(std::ifstream& file)
{
    static_assert(std::is_trivially_copyable_v<T>, "T must be trivially copyable");

    T value;

    file.read(reinterpret_cast<char*>(&value), sizeof(T));

    return value;
}