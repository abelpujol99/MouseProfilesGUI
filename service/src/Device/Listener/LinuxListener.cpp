#include "Device/Listener/LinuxListener.h"

#include <fcntl.h>
#include <iostream>
#include <unistd.h>
#include <poll.h>
#include <linux/uinput.h>
#include <mutex>
#include <condition_variable>

#include "TimeDefines.h"
#include "Event/InputEvent.h"
#include "Managers/DevicesManager.h"

LinuxListener::LinuxListener(std::mutex* mutex, std::condition_variable* conditionVariable) :
    _mutex(mutex), _onInputEventChainChange(conditionVariable)
{}

void LinuxListener::ListenerUpdate(DeviceId deviceId, std::string&& filePath) const
{
    int readFile {open(filePath.c_str(), O_RDONLY | O_NONBLOCK)};

    if (readFile < 0)
    {
        std::cerr << "Failed to open " << filePath << std::endl;
        return;
    }

    ioctl(readFile, EVIOCGRAB, 1);

    DevicesManager& devicesManagerInstance {DevicesManager::GetInstance()};

    input_event event{};

    std::vector<InputEvent> inputEvents;

    while (_keepLooping.load())
    {
        if (ReadWithTimeout(readFile, &event, sizeof(event)) <= 0 || event.type == EV_MSC)
        {
            continue;
        }

        if (event.type == EV_SYN && event.code == SYN_REPORT)
        {
            _mutex->lock();
            const bool isInputEventChainValid {devicesManagerInstance.UpdateDeviceInputEventChain(deviceId, inputEvents)};
            _mutex->unlock();

            if (!isInputEventChainValid)
            {
                devicesManagerInstance.Emit(deviceId, std::move(inputEvents));
            }
            else
            {
                _onInputEventChainChange->notify_all();
            }

            inputEvents.clear();

            continue;
        }

        inputEvents.emplace_back(SystemClock::now(), event.type, event.code, event.value);
    }

    ioctl(readFile, EVIOCGRAB, 0);
    close(readFile);
}

void LinuxListener::StartListening(DeviceId deviceId, std::string&& filePath)
{
    if (_listenerThread.joinable())
    {
        return;
    }

    _listenerThread = std::thread(&LinuxListener::ListenerUpdate, this, deviceId, std::move(filePath));
}

void LinuxListener::StopListening()
{
    _keepLooping.store(false);

    if (!_listenerThread.joinable())
    {
        return;
    }

    _listenerThread.join();
}

ssize_t LinuxListener::ReadWithTimeout(int readFile, void* buffer, size_t size)
{
    pollfd pollFile {};
    pollFile.fd = readFile;
    pollFile.events = POLLIN;

    if (poll(&pollFile, 1, LISTENER_TIMEOUT_MILLIS) <= 0)
    {
        return 0;
    }

    return read(readFile, buffer, size);
}
