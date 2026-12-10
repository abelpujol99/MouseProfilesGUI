#pragma once
#include <memory>

#include "ColorDefines.h"
#include "UI/Elements/Base/DrawableComponent.h"

#include "Utilities/Concepts/DerivedFromDrawRectangleStrategy.h"
#include "UI/Structs/RectangleData.h"

template<DerivedFromDrawRectangleStrategy TDrawRectangleStrategy>
class Rectangle : public DrawableComponent
{
public:

    Rectangle(RectangleData&& rectangleData);

    Rectangle(const Rectangle& other);

    ~Rectangle() override = default;

    [[nodiscard]] std::unique_ptr<Rectangle> Clone() const;

    void Draw(ImDrawList* drawList) override;

private:

    std::unique_ptr<TDrawRectangleStrategy> _drawRectangleStrategy;

    ImColor _color;

    ImColor _currentColor;

    float _rounding;

    float _thickness;
};

template <DerivedFromDrawRectangleStrategy TDrawRectangleStrategy>
Rectangle<TDrawRectangleStrategy>::Rectangle(RectangleData&& rectangleData) :
    DrawableComponent(), _drawRectangleStrategy(std::make_unique<TDrawRectangleStrategy>()), _color(rectangleData.color),
    _currentColor(_color), _rounding(rectangleData.rounding), _thickness(rectangleData.thickness)
{}

template <DerivedFromDrawRectangleStrategy TDrawRectangleStrategy>
Rectangle<TDrawRectangleStrategy>::Rectangle(const Rectangle& other) :
    DrawableComponent(),
    _drawRectangleStrategy(std::make_unique<TDrawRectangleStrategy>()),
    _color(other._color),
    _currentColor(other._currentColor),
    _rounding(other._rounding),
    _thickness(other._thickness)
{}

template <DerivedFromDrawRectangleStrategy TDrawRectangleStrategy>
std::unique_ptr<Rectangle<TDrawRectangleStrategy>> Rectangle<TDrawRectangleStrategy>::Clone() const
{
    return std::make_unique<Rectangle>(*this);
}

template <DerivedFromDrawRectangleStrategy TDrawRectangleStrategy>
void Rectangle<TDrawRectangleStrategy>::Draw(ImDrawList* drawList)
{
    if (_isHidden)
    {
        return;
    }

    _drawRectangleStrategy->DrawRectangle(drawList, _parentTransform->position, _parentTransform->bottomRightPosition,
        _currentColor, _rounding, _thickness);
}