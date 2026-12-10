#include "MVP/View/DeviceProfilesView.h"

#include "AnchorsDefines.h"
#include "PivotDefines.h"
#include "ColorDefines.h"
#include "RectangleDefines.h"
#include "TextDefines.h"
#include "Factory/Font/FontFamilyTypes.h"
#include "Factory/DrawableFactory.h"
#include "UI/Elements/Advanced/Text/TextHorizontalAlignments.h"
#include "UI/Elements/Advanced/Text/TextVerticalAlignments.h"
#include "UI/Structs/TextData.h"
#include "Themes/DeviceProfilesViewThemeDefines.h"

DeviceProfilesView::DeviceProfilesView() : BaseView(), _presenter(std::make_unique<DeviceProfilesPresenter>())
{
    _templateProfileButton = DrawableFactory::CreateButton(RectangleData{GRAY, LOW_ROUNDING, THIN_BORDER},
        TextData{"", TextHorizontalAlignments::CENTER, TextVerticalAlignments::MIDDLE, FontFamilyTypes::ROBOTO_REGULAR,
        TEXT_SIZE, SUB_TITLE_SIZE, WHITE, NO_PADDING}, [&](){});


#pragma region Top Bar
    std::unique_ptr<RectDrawable> topBarRect{std::make_unique<RectDrawable>(RectDrawableData{TOP_BAR_RECT_ANCHORS,
        TOP_BAR_RECT_PIVOT,TOP_BAR_RECT_RELATIVE_POSITION, TOP_BAR_RECT_SIZE})};

    std::unique_ptr<RectDrawable> titleRect {std::make_unique<RectDrawable>(RectDrawableData{TITLE_RECT_ANCHORS,
        TITLE_RECT_PIVOT, TITLE_RECT_RELATIVE_POSITION, TITLE_RECT_SIZE})};

    _title = std::make_unique<Text>(TextData{"", TextHorizontalAlignments::CENTER,
        TextVerticalAlignments::MIDDLE, FontFamilyTypes::ROBOTO_REGULAR, TITLE_SIZE, MAIN_TITLE_SIZE, WHITE, NO_PADDING});

    titleRect->AddDrawableComponent(_title.get());
    topBarRect->AddRectDrawable(std::move(titleRect));

    std::unique_ptr<RectDrawable> backButtonRect {std::make_unique<RectDrawable>(RectDrawableData{BACK_BUTTON_RECT_ANCHORS,
        BACK_BUTTON_RECT_PIVOT, BACK_BUTTON_RECT_RELATIVE_POSITION, BACK_BUTTON_RECT_SIZE})};

    _backButton = DrawableFactory::CreateButton(RectangleData{GRAY, LOW_ROUNDING, THIN_BORDER},
        TextData{"Back", TextHorizontalAlignments::CENTER, TextVerticalAlignments::MIDDLE, FontFamilyTypes::ROBOTO_REGULAR,
            TEXT_SIZE, SUB_TITLE_SIZE, WHITE, NO_PADDING},
            [&]()
            {
                _presenter->OnPressBackButton();
            });

    backButtonRect->AddDrawableComponent(_backButton.get());
    topBarRect->AddRectDrawable(std::move(backButtonRect));

#pragma endregion

#pragma region Current Profile

    std::unique_ptr<RectDrawable> currentProfileRect {std::make_unique<RectDrawable>(RectDrawableData{CURRENT_PROFILE_RECT_ANCHORS,
        CURRENT_PROFILE_RECT_PIVOT, CURRENT_PROFILE_RECT_RELATIVE_POSITION, CURRENT_PROFILE_RECT_SIZE})};

    std::unique_ptr<RectDrawable> currentProfileTitleRect {std::make_unique<RectDrawable>(RectDrawableData{CURRENT_PROFILE_TITLE_RECT_ANCHORS,
        CURRENT_PROFILE_TITLE_RECT_PIVOT, CURRENT_PROFILE_TITLE_RECT_RELATIVE_POSITION, CURRENT_PROFILE_TITLE_RECT_SIZE})};

    _currentProfileTitle = std::make_unique<Text>(TextData{"Current Profile", TextHorizontalAlignments::CENTER,
        TextVerticalAlignments::MIDDLE, FontFamilyTypes::ROBOTO_REGULAR, SUB_TITLE_SIZE, TITLE_SIZE, WHITE, NO_PADDING});

    currentProfileTitleRect->AddDrawableComponent(_currentProfileTitle.get());

    std::unique_ptr<RectDrawable> currentProfileNameRect {std::make_unique<RectDrawable>(RectDrawableData{CURRENT_PROFILE_NAME_RECT_ANCHORS,
        CURRENT_PROFILE_NAME_RECT_PIVOT, CURRENT_PROFILE_NAME_RECT_RELATIVE_POSITION, CURRENT_PROFILE_NAME_RECT_SIZE})};

    _currentProfileName = std::make_unique<Text>(TextData{"Name", TextHorizontalAlignments::CENTER,
        TextVerticalAlignments::MIDDLE, FontFamilyTypes::ROBOTO_REGULAR, TEXT_SIZE, SUB_TITLE_SIZE, WHITE, NO_PADDING});

    currentProfileNameRect->AddDrawableComponent(_currentProfileName.get());

    std::unique_ptr<RectDrawable> currentProfileButtonsRect {std::make_unique<RectDrawable>(RectDrawableData{CURRENT_PROFILE_BUTTONS_RECT_ANCHORS,
        CURRENT_PROFILE_BUTTONS_RECT_PIVOT, CURRENT_PROFILE_BUTTONS_RECT_RELATIVE_POSITION, CURRENT_PROFILE_BUTTONS_RECT_SIZE})};

    std::unique_ptr<RectDrawable> currentProfileEditButtonRect {std::make_unique<RectDrawable>(RectDrawableData{CURRENT_PROFILE_EDIT_BUTTON_RECT_ANCHORS,
        CURRENT_PROFILE_EDIT_BUTTON_RECT_PIVOT, CURRENT_PROFILE_EDIT_BUTTON_RECT_RELATIVE_POSITION, CURRENT_PROFILE_EDIT_BUTTON_RECT_SIZE})};

    _editCurrentProfileButton = DrawableFactory::CreateButton(RectangleData{GRAY, LOW_ROUNDING, THIN_BORDER},
        TextData{"Edit", TextHorizontalAlignments::CENTER, TextVerticalAlignments::MIDDLE, FontFamilyTypes::ROBOTO_REGULAR,
        TEXT_SIZE, SUB_TITLE_SIZE, WHITE, NO_PADDING},
        [&]()
        {
            _presenter->OnPressEditButton();
        });

    currentProfileEditButtonRect->AddDrawableComponent(_editCurrentProfileButton.get());

    std::unique_ptr<RectDrawable> currentProfileUnloadButtonRect {std::make_unique<RectDrawable>(RectDrawableData{CURRENT_PROFILE_UNLOAD_BUTTON_RECT_ANCHORS,
        CURRENT_PROFILE_UNLOAD_BUTTON_RECT_PIVOT, CURRENT_PROFILE_UNLOAD_BUTTON_RECT_RELATIVE_POSITION, CURRENT_PROFILE_UNLOAD_BUTTON_RECT_SIZE})};

    _unloadCurrentProfileButton = DrawableFactory::CreateButton(RectangleData{GRAY, LOW_ROUNDING, THIN_BORDER},
        TextData{"Unload", TextHorizontalAlignments::CENTER, TextVerticalAlignments::MIDDLE, FontFamilyTypes::ROBOTO_REGULAR,
        TEXT_SIZE, SUB_TITLE_SIZE, WHITE, NO_PADDING},
        [&]()
        {
            _presenter->OnPressUnloadButton();
        });

    currentProfileUnloadButtonRect->AddDrawableComponent(_unloadCurrentProfileButton.get());

    currentProfileButtonsRect->AddRectDrawable(std::move(currentProfileEditButtonRect));
    currentProfileButtonsRect->AddRectDrawable(std::move(currentProfileUnloadButtonRect));

    currentProfileRect->AddRectDrawable(std::move(currentProfileTitleRect));
    currentProfileRect->AddRectDrawable(std::move(currentProfileNameRect));
    currentProfileRect->AddRectDrawable(std::move(currentProfileButtonsRect));

#pragma endregion

#pragma region Profile Recycle View

    std::unique_ptr<RectDrawable> profileRecycleViewRect {std::make_unique<RectDrawable>(RectDrawableData{PROFILE_RECYCLE_VIEW_RECT_ANCHORS_SHRANK,
        PROFILE_RECYCLE_VIEW_RECT_PIVOT, PROFILE_RECYCLE_VIEW_RECT_RELATIVE_POSITION, PROFILE_RECYCLE_VIEW_RECT_SIZE})};

    _profileRecycleViewRect = profileRecycleViewRect.get();

    _profilesRecycleView = DrawableFactory::CreateRecycleView(PROFILE_RECYCLE_VIEW_VIEWS_PER_ROW,
        PROFILE_RECYCLE_VIEW_PADDINGS, {0, PROFILE_RECYCLE_VIEW_ROW_HEIGHT}, PROFILE_RECYCLE_VIEW_BUFFER_ROWS,
        [&](RectDrawable* view)
        {
            std::unique_ptr<Button> profileButton {_templateProfileButton->Clone()};

            view->AddDrawableComponent(profileButton.get());

            _profilesButtons.push_back(std::move(profileButton));
        },
        [&]()
        {
            _profilesButtons.pop_back();
        },
        {
            [&](uint8_t items)
            {
                _presenter->SetRecycleViewVisibleItemsCount(items);
            },
            [&](float size)
            {
                _presenter->SetRecyclerViewHeight(size);
            },
            [&](float scrollValue)
            {
                _presenter->OnScroll(scrollValue);
            }
        });

    profileRecycleViewRect->AddDrawableComponent(_profilesRecycleView.get());

#pragma endregion

    AddRectDrawable(std::move(topBarRect));
    AddRectDrawable(std::move(currentProfileRect));
    AddRectDrawable(std::move(profileRecycleViewRect));

    _presenter->SetItemHeight(PROFILE_RECYCLE_VIEW_ROW_HEIGHT + PROFILE_RECYCLE_VIEW_VERTICAL_PADDING * 2);
    _presenter->SetViewsPerRow(PROFILE_RECYCLE_VIEW_VIEWS_PER_ROW);
    _presenter->SetRecyclerViewBufferRows(PROFILE_RECYCLE_VIEW_BUFFER_ROWS);

    _presenter->SubscribeToDeviceProfilesNotifications(DeviceProfilesNotifications::SCROLL_UPDATE, [&](){OnScrollUpdate();});
    _presenter->SubscribeToDeviceProfilesNotifications(DeviceProfilesNotifications::PROFILES_UPDATE, [&](){OnProfilesRead();});
    _presenter->SubscribeToDeviceProfilesNotifications(DeviceProfilesNotifications::CURRENT_PROFILE_UPDATE, [&](){OnCurrentProfileUpdate();});
}

void DeviceProfilesView::SetTitle(std::string title)
{
    _title->SetText(title);

    _presenter->SetDeviceName(title);
}

void DeviceProfilesView::Enable()
{
    _isHidden = false;

    _backButton->Subscribe();

    _editCurrentProfileButton->Subscribe();

    _unloadCurrentProfileButton->Subscribe();

    _profilesRecycleView->Enable();

    _presenter->Restart();
}

void DeviceProfilesView::Disable()
{
    _isHidden = true;

    _backButton->Unsubscribe();

    _editCurrentProfileButton->Unsubscribe();

    _unloadCurrentProfileButton->Unsubscribe();

    _profilesRecycleView->Disable();
}

void DeviceProfilesView::OnScrollUpdate()
{
    _profilesRecycleView->SetCurrentScroll(_presenter->GetCurrentScroll());

    _profilesRecycleView->SetIsFirstItemPresent(_presenter->IsFirstItemPresent());

    _profilesRecycleView->SetIsLastItemPresent(_presenter->IsLastItemPresent());

    OnProfilesRead();
}

void DeviceProfilesView::OnCurrentProfileUpdate()
{
    std::string currentProfileName {_presenter->GetActiveProfileName()};

    _currentProfileName->SetText(currentProfileName);

    if (currentProfileName.empty())
    {
        _currentProfileTitle->Disable();
        _currentProfileName->Disable();
        _editCurrentProfileButton->Disable();
        _unloadCurrentProfileButton->Disable();
        _profileRecycleViewRect->SetAnchors(PROFILE_RECYCLE_VIEW_RECT_ANCHORS_EXPANDED);
        return;
    }

    _profileRecycleViewRect->SetAnchors(PROFILE_RECYCLE_VIEW_RECT_ANCHORS_SHRANK);
}

void DeviceProfilesView::OnProfilesRead()
{
    std::vector<ButtonInfo> buttonsInfo {_presenter->GetVisibleButtons()};

    size_t i{0};

    for (; i < buttonsInfo.size(); ++i)
    {
        ButtonInfo& buttonInfo {buttonsInfo.at(i)};

        Button& button {(*_profilesButtons.at(buttonInfo.index % buttonsInfo.size()))};

        button.SetText(std::move(buttonInfo.text));

        uint8_t index {buttonInfo.index};

        button.SetAction([&, index]()
        {
            _presenter->OnPressRecycleViewButton(index);
        });

        button.Enable();
    }

    for (; i < buttonsInfo.size(); ++i)
    {
        _profilesButtons.at(i)->Disable();
    }
}