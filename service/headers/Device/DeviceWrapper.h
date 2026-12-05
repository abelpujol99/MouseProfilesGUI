#pragma once
#include <condition_variable>

#include "Emitter/RemapperEmitter.h"
#include "Input/InputChain/ChainsHandler.h"
#include "Utilities/Usings/PlatformUsings.h"

class VirtualDeviceData;

class DeviceWrapper
{
public:

    DeviceWrapper(DeviceId deviceId, VirtualDeviceData&& virtualDeviceData);

    PlatformVirtualDevice& GetVirtualDevice();

    ChainsHandler& GetPlatformChainsHandler();

    ~DeviceWrapper();

    void Start(DeviceId deviceId, PlatformListenerData&& platformListenerData);

private:

    void Destroy();

    std::unique_ptr<std::mutex> _mutex;
    std::unique_ptr<std::condition_variable> _onInputEventChainIsValid;

    PlatformVirtualDevice _platformVirtualDevice;
    ChainsHandler _chainsHandler;
    PlatformListener _platformListener;
    RemapperEmitter _remapperEmitter;

};
