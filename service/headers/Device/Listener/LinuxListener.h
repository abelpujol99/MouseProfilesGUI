#pragma once

#include <thread>
#include <string>

#include "DeviceUsings.h"

namespace std
{
    class mutex;
    class condition_variable;
}

class LinuxListener
{
public:

    LinuxListener(std::mutex* mutex, std::condition_variable* conditionVariable);

    LinuxListener(const LinuxListener& other) = delete;
    LinuxListener& operator=(const LinuxListener& other) = delete;
    LinuxListener(LinuxListener&& other) = delete;
    LinuxListener& operator=(LinuxListener&& other) = delete;

    ~LinuxListener() = default;

    void StartListening(DeviceId deviceId, std::string&& filePath);

    void StopListening();

private:

    void ListenerUpdate(DeviceId deviceId, std::string&& filePath) const;

    static ssize_t ReadWithTimeout(int readFile, void* buffer, size_t size);

    std::mutex* _mutex;

    std::condition_variable* _onInputEventChainChange;

    std::atomic<bool> _keepLooping {true};

    std::thread _listenerThread;
};
