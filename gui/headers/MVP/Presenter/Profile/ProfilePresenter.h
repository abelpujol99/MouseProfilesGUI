#pragma once

#include "MVP/Presenter/Profile/ProfileNotifications.h"
#include "MVP/Model/ServiceModel.h"
#include "MVP/Presenter/RecycleViewPresenter.h"
#include "Notification/NotificationBus.h"
#include "Utilities/Structs/ButtonInfo.h"

class ProfilePresenter
{
public:

    ProfilePresenter();

    void SetDeviceName(std::string deviceName);

    void SetProfileIndex(uint8_t profileIndex);

    void Restart();

    [[nodiscard]] std::string GetTitle() const;

#pragma region InputChain List

    void SetInputChainsRecyclerViewHeight(float recyclerViewHeight);

    void SetInputChainsViewsPerRow(uint8_t viewsPerRow);

    void SetInputChainsItemHeight(float itemHeight);

    void SetInputChainsRecycleViewVisibleItemsCount(uint8_t visibleItemsCount);

    void SetInputChainsRecyclerViewBufferRows(uint8_t bufferRows);

    void OnInputChainsScroll(float scrollValue);

    [[nodiscard]] float GetInputChainsCurrentScroll() const;

    [[nodiscard]] std::vector<ButtonInfo> GetInputChainsVisibleButtons() const;

    [[nodiscard]] bool IsInputChainsFirstItemPresent() const;

    [[nodiscard]] bool IsInputChainsLastItemPresent() const;

    void OnPressInputChainsRecycleViewButton(uint8_t index);

    void OnPressInputChainsDeleteButton(uint8_t index);

    void AddProfileChain() const;

#pragma endregion

#pragma region Output List

    void SetSwitchToSubProfileRecyclerViewHeight(float recyclerViewHeight);

    void SetSwitchToSubProfileViewsPerRow(uint8_t viewsPerRow);

    void SetSwitchToSubProfileItemHeight(float itemHeight);

    void SetSwitchToSubProfileRecycleViewVisibleItemsCount(uint8_t visibleItemsCount);

    void SetSwitchToSubProfileRecyclerViewBufferRows(uint8_t bufferRows);

    void OnSwitchToSubProfileScroll(float scrollValue);

    [[nodiscard]] float GetSwitchToSubProfileCurrentScroll() const;

    [[nodiscard]] std::vector<ButtonInfo> GetSwitchToSubProfileVisibleButtons() const;

    [[nodiscard]] bool IsSwitchToSubProfileFirstItemPresent() const;

    [[nodiscard]] bool IsSwitchToSubProfileLastItemPresent() const;

    void OnPressSwitchToSubProfileRecycleViewButton(uint8_t index);

#pragma endregion

    void OnPressBackButton();

    void OnPressLoadUnloadButton();

    void OnPressLinkButton();

    void OnPressSubProfileAddButton();

    void OnPressInputRecordButton();

    void OnPressEmitInputEventButton();

    void OnPressMacroButton();

    void OnPressSwitchToSubProfileButton();

    void OnPressShutdownApplicationButton();

    std::function<void()>* SubscribeToProfileNotifications(ProfileNotifications profileNotification, std::function<void()>&& action);
    void UnsubscribeToProfileNotifications(ProfileNotifications profileNotification, std::function<void()>*&& action);

private:

    ServiceModel& _serviceModel;

    std::string _deviceName;

    uint8_t _profileIndex;

    uint8_t _currentSubProfileIndex;

    uint8_t _currentCodeRemapIndex;

    Profile _profile;

    ProfileChain _profileChain;

    NotificationBus<ProfileNotifications> _profileNotifications;

    RecycleViewPresenter _subProfileRecycleViewPresenter;

    RecycleViewPresenter _inputRecycleViewPresenter;

    RecycleViewPresenter _switchToSubProfileRecycleViewPresenter;
};
