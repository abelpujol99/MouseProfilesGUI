#include "Device/Emitter/RemapperEmitter.h"

#include <condition_variable>
#include <mutex>

#include "TimeDefines.h"
#include "Managers/DevicesManager.h"

RemapperEmitter::RemapperEmitter(std::mutex* mutex, std::condition_variable* onInputEventChainIsValid) :
    _mutex(mutex), _onInputEventChainChanges(onInputEventChainIsValid)
{}

void RemapperEmitter::EmitterUpdate(const DeviceId deviceId)
{
    DevicesManager& devicesManagerInstance {DevicesManager::GetInstance()};

    devicesManagerInstance.SubscribeToDeviceRegisterInputEvent(deviceId, [&]()
    {
        _hasChainChanged.store(true);
    });

    while (_keepLooping.load())
    {
        std::unique_lock<std::mutex> lock{*_mutex};

        _onInputEventChainChanges->wait_for(lock, Duration(RELATIVE_INPUT_TIMEOUT), [&]()
        {
            return !_keepLooping.load();
        });

        if (!_keepLooping.load())
        {
            break;
        }

        if (!_hasChainChanged.exchange(false) && !devicesManagerInstance.RemoveDeviceOutdatedRelativeInputs(deviceId))
        {
            continue;
        }

        lock.unlock();

        devicesManagerInstance.StopExecutingDeviceChains(deviceId);

        devicesManagerInstance.ExecuteDeviceChains(deviceId);
    }

    devicesManagerInstance.UnsubscribeToDeviceRegisterInputEvent(deviceId);
}

void RemapperEmitter::StartEmitting(const DeviceId deviceId)
{
    if (_emitterThread.joinable())
    {
        return;
    }

    _emitterThread = std::thread(&RemapperEmitter::EmitterUpdate, this, deviceId);
}

void RemapperEmitter::StopEmitting()
{
    _keepLooping.store(false);

    if (!_emitterThread.joinable())
    {
        return;
    }

    _emitterThread.join();
}
