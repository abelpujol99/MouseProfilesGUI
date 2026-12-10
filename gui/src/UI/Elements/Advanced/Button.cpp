#include "UI/Elements/Advanced/Button.h"

#include "Managers/Gestures/ClickableManager.h"
#include "Utilities/UI/Boundaries.h"

Button::Button(std::function<void()>&& action) :
        DrawableComponent(), _action(action)
{}

Button::Button(const Button& other) :
    DrawableComponent(),
    _rectangle(other._rectangle->Clone()),
    _text(other._text->Clone()),
    _action(other._action)
{}

Button::~Button() noexcept
{
    Button::Unsubscribe();
}

void Button::SetRectangle(std::unique_ptr<Rectangle<DrawFilledRectangle>>&& foregroundRectangle)
{
    _rectangle = std::move(foregroundRectangle);
}

void Button::SetTextComponent(std::unique_ptr<Text>&& text)
{
    _text = std::move(text);
}

void Button::SetText(std::string&& text) const
{
    _text->SetText(text);
}

void Button::SetParentTransform(Transform* parentTransform)
{
    DrawableComponent::SetParentTransform(parentTransform);

    _rectangle->SetParentTransform(parentTransform);

    _text->SetParentTransform(parentTransform);
}

bool Button::CanBeClicked(const ImVec2& mousePosition) const
{
    return !_isHidden &&
        Utilities::Boundaries::IsPositionInsideBoundaries(mousePosition, _parentTransform->position,
                _parentTransform->bottomRightPosition);
}

void Button::SetAction(std::function<void()>&& action)
{
    _action = action;
}

void Button::Click()
{
    _action();
}

void Button::Subscribe()
{
    ClickableManager::GetInstance().AddClickable(this);
}

void Button::Unsubscribe()
{
    ClickableManager::GetInstance().RemoveClickable(this);
}

void Button::Enable()
{
    BaseDisplay::Enable();

    Subscribe();

    _rectangle->Enable();

    _text->Enable();
}

void Button::Disable()
{
    BaseDisplay::Disable();

    Unsubscribe();

    _rectangle->Disable();

    _text->Disable();
}

std::unique_ptr<Button> Button::Clone() const
{
    return std::make_unique<Button>(*this);
}

void Button::Draw(ImDrawList* drawList)
{
    if (_isHidden)
    {
        return;
    }

    _rectangle->Draw(drawList);

    _text->Draw(drawList);
}

void Button::OnParentSizeUpdated()
{
    _rectangle->OnParentSizeUpdated();

    _text->OnParentSizeUpdated();
}
