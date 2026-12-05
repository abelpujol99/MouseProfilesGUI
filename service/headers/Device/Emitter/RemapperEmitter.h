#pragma once

#include <thread>

#include "DeviceUsings.h"

namespace std
{
    class mutex;
    class condition_variable;
}

class RemapperEmitter
{
public:

    RemapperEmitter(std::mutex* mutex, std::condition_variable* onInputEventChainIsValid);

    RemapperEmitter(const RemapperEmitter& other) = delete;
    RemapperEmitter& operator=(const RemapperEmitter& other) = delete;
    RemapperEmitter(RemapperEmitter&& other) = delete;
    RemapperEmitter& operator=(RemapperEmitter&& other) = delete;

    ~RemapperEmitter() = default;

    void StartEmitting(const DeviceId deviceId);

    void StopEmitting();

private:

    void EmitterUpdate(const DeviceId deviceId);

    std::mutex* const _mutex;

    std::condition_variable* const _onInputEventChainChanges;

    std::atomic<bool> _hasChainChanged {false};

    std::atomic<bool> _keepLooping {true};

    std::thread _emitterThread;
};
