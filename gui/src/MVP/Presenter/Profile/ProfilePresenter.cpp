#include "MVP/Presenter/Profile/ProfilePresenter.h"

#include "Managers/MVPManager.h"
#include "Managers/View/DrawManager.h"

ProfilePresenter::ProfilePresenter() : _serviceModel(MVPManager::GetInstance().GetServiceModel())
{
    ProfileNotifications profileNotificationCount {ProfileNotifications::COUNT};

    for (ProfileNotifications i{ProfileNotifications::TITLE_UPDATE}; i != profileNotificationCount; ++i)
    {
        _profileNotifications.AddEntry(i);
    }

    _serviceModel.SubscribeToProfileName([&](std::string profileName)
    {
        _profile.name = profileName;

        _profileNotifications.TriggerNotification(ProfileNotifications::TITLE_UPDATE);
    });

    _serviceModel.SubscribeToProfileChain([&](ProfileChain profileChain)
    {
        _profileChain = profileChain;

        _profileChain.codeValueChain.emplace_back();

        _inputRecycleViewPresenter.SetListLength(_profileChain.codeValueChain.size());

        _profileNotifications.TriggerNotification(ProfileNotifications::INPUT_SCROLL_UPDATE);
    });
}

void ProfilePresenter::SetDeviceName(std::string deviceName)
{
    _deviceName = std::move(deviceName);
}

void ProfilePresenter::SetProfileIndex(uint8_t profileIndex)
{
    _profileIndex = profileIndex;

    _serviceModel.RefreshProfile(profileIndex);
}

void ProfilePresenter::Restart()
{
    _subProfileRecycleViewPresenter.Reset();

    _inputRecycleViewPresenter.Reset();
}

std::string ProfilePresenter::GetTitle() const
{
    return {_deviceName + " - " + _profile.name};
}

void ProfilePresenter::SetInputChainsRecyclerViewHeight(float recyclerViewHeight)
{
    _inputRecycleViewPresenter.SetRecyclerViewHeight(recyclerViewHeight);
}

void ProfilePresenter::SetInputChainsViewsPerRow(uint8_t viewsPerRow)
{
    _inputRecycleViewPresenter.SetViewsPerRow(viewsPerRow);
}

void ProfilePresenter::SetInputChainsItemHeight(float itemHeight)
{
    _inputRecycleViewPresenter.SetItemHeight(itemHeight);
}

void ProfilePresenter::SetInputChainsRecycleViewVisibleItemsCount(uint8_t visibleItemsCount)
{
    _inputRecycleViewPresenter.SetRecycleViewVisibleItemsCount(visibleItemsCount);
}

void ProfilePresenter::SetInputChainsRecyclerViewBufferRows(uint8_t bufferRows)
{
    _inputRecycleViewPresenter.SetRecyclerViewBufferRows(bufferRows);
}

void ProfilePresenter::OnInputChainsScroll(float scrollValue)
{
    _inputRecycleViewPresenter.OnScroll(scrollValue);

    _profileNotifications.TriggerNotification(ProfileNotifications::INPUT_SCROLL_UPDATE);
}

float ProfilePresenter::GetInputChainsCurrentScroll() const
{
    return _inputRecycleViewPresenter.GetCurrentScroll();
}

std::vector<ButtonInfo> ProfilePresenter::GetInputChainsVisibleButtons() const
{
    std::vector<uint8_t> visibleItemsIndex {_inputRecycleViewPresenter.GetVisibleItemsIndex()};

    size_t visibleItemsIndexCount {visibleItemsIndex.size()};

    std::vector<ButtonInfo> buttonsInfo;

    if (visibleItemsIndexCount == 1)
    {
        buttonsInfo.emplace_back("+", 0);
        return buttonsInfo;
    }

    buttonsInfo.reserve(visibleItemsIndexCount);

    bool isLastItemPresent {_inputRecycleViewPresenter.IsLastItemPresent()};

    if (isLastItemPresent)
    {
        visibleItemsIndexCount--;
    }

    size_t i{0};

    for (; i < visibleItemsIndexCount; ++i)
    {
        uint8_t index {visibleItemsIndex.at(i)};

        std::string keyName;

        const Code& code {_profileChain.codeValueChain.at(index).code};

        if (code == 0)
        {
            keyName = "Unset";
        }
        else
        {
            keyName = "Key ";

            keyName += std::to_string(_profileChain.codeValueChain.at(index).code);
        }

        buttonsInfo.emplace_back(keyName, index);
    }

    if (isLastItemPresent)
    {
        buttonsInfo.emplace_back("+", i);
    }

    return buttonsInfo;
}

bool ProfilePresenter::IsInputChainsFirstItemPresent() const
{
    return _inputRecycleViewPresenter.IsFirstItemPresent();
}

bool ProfilePresenter::IsInputChainsLastItemPresent() const
{
    return _inputRecycleViewPresenter.IsLastItemPresent();
}

void ProfilePresenter::OnPressInputChainsRecycleViewButton(uint8_t index)
{
    if (index == _profileChain.codeValueChain.size() - 1)
    {
        AddProfileChain();
        return;
    }

    _currentCodeRemapIndex = index;

    _profileNotifications.TriggerNotification(ProfileNotifications::DETAILS_UPDATE);
}

void ProfilePresenter::OnPressInputChainsDeleteButton(uint8_t index)
{
    //TODO
}

void ProfilePresenter::AddProfileChain() const
{
    _serviceModel.AddProfileChain(_profileIndex, {});
}

void ProfilePresenter::SetSwitchToSubProfileRecyclerViewHeight(float recyclerViewHeight)
{
    _switchToSubProfileRecycleViewPresenter.SetRecyclerViewHeight(recyclerViewHeight);
}

void ProfilePresenter::SetSwitchToSubProfileViewsPerRow(uint8_t viewsPerRow)
{
    _switchToSubProfileRecycleViewPresenter.SetViewsPerRow(viewsPerRow);
}

void ProfilePresenter::SetSwitchToSubProfileItemHeight(float itemHeight)
{
    _switchToSubProfileRecycleViewPresenter.SetItemHeight(itemHeight);
}

void ProfilePresenter::SetSwitchToSubProfileRecycleViewVisibleItemsCount(uint8_t visibleItemsCount)
{
    _switchToSubProfileRecycleViewPresenter.SetRecycleViewVisibleItemsCount(visibleItemsCount);
}

void ProfilePresenter::SetSwitchToSubProfileRecyclerViewBufferRows(uint8_t bufferRows)
{
    _switchToSubProfileRecycleViewPresenter.SetRecyclerViewBufferRows(bufferRows);
}

void ProfilePresenter::OnSwitchToSubProfileScroll(float scrollValue)
{
    _switchToSubProfileRecycleViewPresenter.OnScroll(scrollValue);
}

float ProfilePresenter::GetSwitchToSubProfileCurrentScroll() const
{
    return _switchToSubProfileRecycleViewPresenter.GetCurrentScroll();
}

std::vector<ButtonInfo> ProfilePresenter::GetSwitchToSubProfileVisibleButtons() const
{
    std::vector<ButtonInfo> buttonsInfo;

    //TODO

    return buttonsInfo;
}

bool ProfilePresenter::IsSwitchToSubProfileFirstItemPresent() const
{
    return _switchToSubProfileRecycleViewPresenter.IsFirstItemPresent();
}

bool ProfilePresenter::IsSwitchToSubProfileLastItemPresent() const
{
    return _switchToSubProfileRecycleViewPresenter.IsLastItemPresent();
}

void ProfilePresenter::OnPressSwitchToSubProfileRecycleViewButton(uint8_t index)
{
    //TODOO
}

void ProfilePresenter::OnPressBackButton()
{
    DrawManager::GetInstance().EnableDeviceProfilesView(_deviceName);
}

void ProfilePresenter::OnPressLoadUnloadButton()
{
}

void ProfilePresenter::OnPressLinkButton()
{
}

void ProfilePresenter::OnPressSubProfileAddButton()
{
}

void ProfilePresenter::OnPressInputRecordButton()
{
}

void ProfilePresenter::OnPressEmitInputEventButton()
{

}

void ProfilePresenter::OnPressMacroButton()
{

}

void ProfilePresenter::OnPressSwitchToSubProfileButton()
{
}

void ProfilePresenter::OnPressShutdownApplicationButton()
{
}

std::function<void()>* ProfilePresenter::SubscribeToProfileNotifications(
    ProfileNotifications profileNotification, std::function<void()>&& action)
{
    return _profileNotifications.Subscribe(profileNotification, std::move(action));
}

void ProfilePresenter::UnsubscribeToProfileNotifications(ProfileNotifications profileNotification,
    std::function<void()>*&& action)
{
    _profileNotifications.Unsubscribe(profileNotification, std::move(action));
}
