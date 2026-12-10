#include "MVP/View/DevicesView.h"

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
#include "Themes/DevicesViewThemeDefines.h"

DevicesView::DevicesView() : BaseView(), _presenter(std::make_unique<DevicesPresenter>())
{
    _templateDeviceButton = DrawableFactory::CreateButton(RectangleData{GRAY, LOW_ROUNDING, THIN_BORDER},
        TextData{"", TextHorizontalAlignments::CENTER, TextVerticalAlignments::MIDDLE, FontFamilyTypes::ROBOTO_REGULAR,
        TEXT_SIZE, SUB_TITLE_SIZE, WHITE, LOW_PADDING}, [&](){});

#pragma region Top Bar

    std::unique_ptr<RectDrawable> topBarRect{std::make_unique<RectDrawable>(RectDrawableData{TOP_BAR_RECT_ANCHORS,
        TOP_BAR_RECT_PIVOT, TOP_BAR_RECT_RELATIVE_POSITION,  TOP_BAR_RECT_SIZE})};

    std::unique_ptr<RectDrawable> titleRect {std::make_unique<RectDrawable>(RectDrawableData{TITLE_RECT_ANCHORS,
        TITLE_RECT_PIVOT, TITLE_RECT_RELATIVE_POSITION, TITLE_RECT_SIZE})};

    _title = std::make_unique<Text>(TextData{"Devices", TextHorizontalAlignments::CENTER,
        TextVerticalAlignments::MIDDLE, FontFamilyTypes::ROBOTO_REGULAR, TITLE_SIZE, MAIN_TITLE_SIZE, WHITE, NO_PADDING});

    titleRect->AddDrawableComponent(_title.get());
    topBarRect->AddRectDrawable(std::move(titleRect));

    std::unique_ptr<RectDrawable> reloadButtonRect {std::make_unique<RectDrawable>(RectDrawableData{RELOAD_BUTTON_RECT_ANCHORS,
        RELOAD_BUTTON_RECT_PIVOT, RELOAD_BUTTON_RECT_RELATIVE_POSITION, RELOAD_BUTTON_RECT_SIZE})};

    _reloadButton = DrawableFactory::CreateButton(RectangleData{GRAY, LOW_ROUNDING, THIN_BORDER},
        TextData{"Reload", TextHorizontalAlignments::CENTER, TextVerticalAlignments::MIDDLE, FontFamilyTypes::ROBOTO_REGULAR,
            TEXT_SIZE, SUB_TITLE_SIZE, WHITE, NO_PADDING},
            [&]()
            {
                _presenter->OnPressReloadButton();
            });

    reloadButtonRect->AddDrawableComponent(_reloadButton.get());
    topBarRect->AddRectDrawable(std::move(reloadButtonRect));

#pragma endregion

#pragma region Devices Recycle View

    std::unique_ptr<RectDrawable> devicesRecycleViewRect {std::make_unique<RectDrawable>(RectDrawableData{DEVICES_RECYCLE_VIEW_RECT_ANCHORS,
        DEVICES_RECYCLE_VIEW_RECT_PIVOT, DEVICES_RECYCLE_VIEW_RECT_RELATIVE_POSITION, DEVICES_RECYCLE_VIEW_RECT_SIZE})};

    _devicesRecycleView = DrawableFactory::CreateRecycleView(DEVICES_RECYCLE_VIEW_VIEWS_PER_ROW,
        DEVICES_RECYCLE_VIEW_PADDINGS, {0, DEVICES_RECYCLE_VIEW_ROW_HEIGHT}, DEVICES_RECYCLE_VIEW_BUFFER_ROWS,
        [&](RectDrawable* view)
        {
            std::unique_ptr<Button> deviceViewButton {_templateDeviceButton->Clone()};

            view->AddDrawableComponent(deviceViewButton.get());

            _devicesButtons.push_back(std::move(deviceViewButton));
        },
        [&]()
        {
            _devicesButtons.pop_back();
        },
        {
            [&](uint8_t items)
            {
                _presenter->SetRecycleViewVisibleItemsCount(items);
            },
            [&](float size)
            {
                _presenter->SetRecyclerViewHeight(size);
                _presenter->OnPressReloadButton();
            },
            [&](float scrollValue)
            {
                _presenter->OnScroll(scrollValue);
            }
        });

    devicesRecycleViewRect->AddDrawableComponent(_devicesRecycleView.get());

#pragma endregion

    AddRectDrawable(std::move(topBarRect));
    AddRectDrawable(std::move(devicesRecycleViewRect));

    _presenter->SetItemHeight(DEVICES_RECYCLE_VIEW_ROW_HEIGHT + DEVICES_RECYCLE_VIEW_VERTICAL_PADDING * 2);
    _presenter->SetViewsPerRow(DEVICES_RECYCLE_VIEW_VIEWS_PER_ROW);
    _presenter->SetRecyclerViewBufferRows(DEVICES_RECYCLE_VIEW_BUFFER_ROWS);

    _presenter->SubscribeToDevicesNotifications(DevicesNotifications::SCROLL_UPDATE, [&](){OnScrollUpdate();});
    _presenter->SubscribeToDevicesNotifications(DevicesNotifications::DEVICES_UPDATE, [&](){OnDevicesRead();});
}

void DevicesView::Enable()
{
    BaseView::Enable();

    _reloadButton->Subscribe();

    _presenter->Restart();
}

void DevicesView::Disable()
{
    BaseView::Disable();

    _reloadButton->Unsubscribe();
}

void DevicesView::OnScrollUpdate()
{
    _devicesRecycleView->SetCurrentScroll(_presenter->GetCurrentScroll());

    _devicesRecycleView->SetIsFirstItemPresent(_presenter->IsFirstItemPresent());

    _devicesRecycleView->SetIsLastItemPresent(_presenter->IsLastItemPresent());

    OnDevicesRead();
}

void DevicesView::OnDevicesRead()
{
    std::vector<ButtonInfo> buttonsInfo {_presenter->GetVisibleButtons()};

    size_t i{0};

    for (; i < buttonsInfo.size(); ++i)
    {
        ButtonInfo& buttonInfo {buttonsInfo.at(i)};

        Button& button {(*_devicesButtons.at(buttonInfo.index % buttonsInfo.size()))};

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
        _devicesButtons.at(i)->Disable();
    }
}