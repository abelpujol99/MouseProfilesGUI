#pragma once

#include "MVP/View/DevicesView.h"
#include "MVP/View/DeviceProfilesView.h"
#include "MVP/View/ProfileView.h"

class DrawManager
{
public:

    ~DrawManager() noexcept;

    DrawManager(const DrawManager& other) = delete;
    DrawManager& operator=(const DrawManager& other) = delete;
    DrawManager(DrawManager&& other) = delete;
    DrawManager& operator=(DrawManager&& other) = delete;

    static DrawManager& GetInstance();

    void EnableDevicesView();

    void EnableDeviceProfilesView(std::string deviceName);

    void EnableProfileView(std::string deviceName, uint8_t profileIndex);

    void DrawElements(ImDrawList* drawList) const;

private:

    DrawManager();

    static DrawManager* _drawManagerInstance;

    BaseView* _currentView;

    DevicesView _devicesView;
    DeviceProfilesView _deviceProfilesView;
    ProfileView _profileView;
};
