#pragma once
#include "Strategies/DrawStrategy/Rectangle/DrawFilledRectangle.h"
#include "UI/Interactions/IClickable.h"

#include "UI/Elements/Intermediate/Rectangle.h"
#include "../Intermediate/Text.h"

class Button : public DrawableComponent, public IClickable
{

public:

    Button(std::function<void()>&& action);

    Button(const Button& other);

    ~Button() noexcept override;

    void SetRectangle(std::unique_ptr<Rectangle<DrawFilledRectangle>>&& foregroundRectangle);

    void SetTextComponent(std::unique_ptr<Text>&& text);

    void SetText(std::string&& text) const;

    void SetParentTransform(Transform* parentTransform) override;

    void OnParentSizeUpdated() override;

    [[nodiscard]] bool CanBeClicked(const ImVec2& mousePosition) const override;

    void SetAction(std::function<void()>&& action);

    void Click() override;

    void Subscribe() override;

    void Unsubscribe() override;

    void Enable() override;

    void Disable() override;

    [[nodiscard]] std::unique_ptr<Button> Clone() const;

    void Draw(ImDrawList* drawList) override;

private:

    std::unique_ptr<Rectangle<DrawFilledRectangle>> _rectangle;

    std::unique_ptr<Text> _text;

    std::function<void()> _action;
};