#include "Device/DeviceWrapper.h"

#include <condition_variable>
#include <mutex>

#include "Device/VirtualDeviceData.h"
#include "Factory/VirtualDeviceFactory.h"

DeviceWrapper::DeviceWrapper(DeviceId deviceId, VirtualDeviceData&& virtualDeviceData) :
    _mutex(std::make_unique<std::mutex>()),
    _onInputEventChainIsValid(std::make_unique<std::condition_variable>()),
#ifdef __linux__
    _platformVirtualDevice(VirtualDeviceFactory::CreateLinuxVirtualDevice(std::move(virtualDeviceData))),
#elif defined(__WIN32)
    _platformVirtualDevice(VirtualDeviceFactory::CreateWindowsVirtualDevice(std::move(virtualDeviceData))),
#endif
    _platformListener(_mutex.get(), _onInputEventChainIsValid.get()),
    _remapperEmitter(_mutex.get(), _onInputEventChainIsValid.get())
{}

DeviceWrapper::~DeviceWrapper()
{
    Destroy();
}

void DeviceWrapper::Start(DeviceId deviceId, PlatformListenerData&& platformListenerData)
{
    _platformListener.StartListening(deviceId, std::move(platformListenerData));
    _remapperEmitter.StartEmitting(deviceId);
}

PlatformVirtualDevice& DeviceWrapper::GetVirtualDevice()
{
    return _platformVirtualDevice;
}

ChainsHandler& DeviceWrapper::GetPlatformChainsHandler()
{
    return _chainsHandler;
}

void DeviceWrapper::Destroy()
{
    _platformVirtualDevice.Destroy();
    _platformListener.StopListening();
    _remapperEmitter.StopEmitting();
}
