#include "Managers/View/DrawManager.h"

#include <utility>

DrawManager* DrawManager::_drawManagerInstance {nullptr};

DrawManager::DrawManager()
{
    _currentView = &_devicesView;
    _currentView->Enable();
}

DrawManager::~DrawManager() noexcept
{
    delete _drawManagerInstance;
}

DrawManager& DrawManager::GetInstance()
{
    if (_drawManagerInstance == nullptr)
    {
        _drawManagerInstance = new DrawManager();
    }

    return *_drawManagerInstance;
}

void DrawManager::EnableDevicesView()
{
    _currentView->Disable();
    _currentView = &_devicesView;
    _currentView->Enable();
}

void DrawManager::EnableDeviceProfilesView(std::string deviceName)
{
    _currentView->Disable();
    _deviceProfilesView.SetTitle(std::move(deviceName));
    _currentView = &_deviceProfilesView;
    _currentView->Enable();
}

void DrawManager::EnableProfileView(std::string deviceName, uint8_t profileIndex)
{
    _currentView->Disable();
    _profileView.SetDeviceName(std::move(deviceName));
    _profileView.SetProfileIndex(profileIndex);
    _currentView = &_profileView;
    _currentView->Enable();
}

void DrawManager::DrawElements(ImDrawList* drawList) const
{
    _currentView->Draw(drawList);
}
