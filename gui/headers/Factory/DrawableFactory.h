#pragma once

#include <functional>
#include <memory>

#include "UI/Elements/Intermediate/Texture.h"
#include "UI/Elements/Advanced/Button.h"
#include "UI/Elements/Advanced/Text/TextBox.h"
#include "UI/Elements/Advanced/RecycleView/RecycleView.h"
#include "UI/Elements/Advanced/RecycleView/RecycleViewActions.h"
#include "UI/Elements/Advanced/Dropdown.h"
#include "Strategies/TextStrategy/ApplyKey.h"
#include "Strategies/TextStrategy/DisplayKey.h"
#include "UI/Structs/TextData.h"
#include "AnchorsDefines.h"
#include "PivotDefines.h"
#include "UI/Elements/Intermediate/Text.h"

template<DerivedFromDrawRectangleStrategy TDrawRectangleStrategy>
class Rectangle;

class DrawableFactory
{
public:

    DrawableFactory() = delete;

    static std::unique_ptr<TextBox<ApplyKey>> CreateTextBox(RectangleData&& rectangleData, TextData&& textData);

    static std::unique_ptr<TextBox<DisplayKey>> CreateDisplayTextBox(RectangleData&& rectangleData, TextData&& textData);

    static std::unique_ptr<Button> CreateButton(RectangleData&& rectangleData, TextData&& textData,
        std::function<void()>&& action);

    static std::unique_ptr<RecycleView> CreateRecycleView(uint8_t viewsPerRow, ImVec2&& marginBetweenViews, ImVec2&& rowsSize,
        uint8_t bufferRows, std::function<void(RectDrawable*)>&& addDefault, std::function<void()>&& removeLastViewComponents,
        RecycleViewActions&& devicesPresenterActions);

    /*static std::unique_ptr<Dropdown> CreateDropdown(RectangleData&& buttonRectangleData,
        TextData&& buttonTextData, float distanceY, ImVec2&& dropdownWindowsSize, uint8_t viewsPerRow, ImVec2&& marginBetweenViews,
        ImVec2&& rowsSize, uint8_t bufferRows, std::function<void(RectDrawable*)>&& addDefault,
        std::function<void()>&& removeLastViewComponents, RecycleViewActions&& devicesPresenterActions, bool isHidden = false);*/
};