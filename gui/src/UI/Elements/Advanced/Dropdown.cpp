#include "UI/Elements/Advanced/Dropdown.h"

#include "ColorDefines.h"
#include "RectangleDefines.h"
#include "Factory/DrawableFactory.h"

Dropdown::Dropdown(std::unique_ptr<Button>&& button, std::unique_ptr<RectDrawable>&& recycleViewContainer,
    std::unique_ptr<RecycleView>&& recycleView, bool isHidden) :
        DrawableComponent(), _button(std::move(button)), _recycleViewContainer(std::move(recycleViewContainer)),
        _recycleView(std::move(recycleView))
{
    _button->SetAction([&]() {
        _recycleViewContainer->Enable();
    });

    _recycleViewContainer->AddDrawableComponent(_recycleView.get());

    _button->SetParentTransform(&_transform);
    _recycleViewContainer->SetParentTransform(&_transform);

    _rectangle = std::make_unique<Rectangle<DrawFilledRectangle>>(RectangleData{GRAY, LOW_ROUNDING, THIN_BORDER});
    _recycleViewContainer->AddDrawableComponent(_rectangle.get());
}

void Dropdown::Enable()
{
    _rectangle->Enable();

    _button->Enable();

    _recycleViewContainer->Enable();

    _recycleView->Enable();
}

void Dropdown::Disable()
{
    _rectangle->Disable();

    _button->Disable();

    _recycleViewContainer->Disable();

    _recycleView->Disable();
}

void Dropdown::OnParentPositionUpdated()
{
    DrawableComponent::OnParentPositionUpdated();

    _transform.position = _parentTransform->position;

    _recycleViewContainer->UpdateAttributes();
}

void Dropdown::OnParentBottomRightPositionUpdated()
{
    DrawableComponent::OnParentBottomRightPositionUpdated();

    _transform.bottomRightPosition = _parentTransform->bottomRightPosition;

    _recycleViewContainer->UpdateAttributes();
}

void Dropdown::OnParentSizeUpdated()
{
    DrawableComponent::OnParentSizeUpdated();

    _recycleViewContainer->UpdateAttributes();
}

void Dropdown::Draw(ImDrawList* drawList)
{
    if (_isHidden)
    {
        return;
    }

    _recycleViewContainer->Draw(drawList);

    _button->Draw(drawList);
}
