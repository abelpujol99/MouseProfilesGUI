#pragma once
#include <utility>

#include "Utilities/Concepts/DerivedFromBaseProcessDataStrategy.h"
#include "UI/Interactions/ISelectable.h"

#include "UI/Elements/Intermediate/Rectangle.h"
#include "UI/Elements/Intermediate/Text.h"
#include "Managers/Gestures/SelectableManager.h"
#include "Strategies/DrawStrategy/Rectangle/DrawEmptyRectangle.h"
#include "Utilities/UI/Boundaries.h"

template<DerivedFromBaseProcessDataStrategy TProcessData>
class TextBox : public DrawableComponent, public ISelectable
{
public:

    TextBox(std::string placeHolder);

    TextBox(const TextBox& other);

    ~TextBox() noexcept override;

    void SetRectangle(std::unique_ptr<Rectangle<DrawEmptyRectangle>> rectangle);

    void SetTextComponent(std::unique_ptr<Text> text);

    void SetParentTransform(Transform* parentTransform) override;

    [[nodiscard]] bool CanBeSelected(const ImVec2& mousePosition) override;

    void OnSelect() override;

    void OnUnselect() override;

    void Subscribe() override;

    void Unsubscribe() override;

    void Enable() override;

    void Disable() override;

    [[nodiscard]] std::unique_ptr<TextBox<TProcessData>> Clone() const;

    void Draw(ImDrawList* drawList) override;

private:

    std::string _placeHolder;

    std::unique_ptr<TProcessData> _processDataStrategy;

    std::unique_ptr<Rectangle<DrawEmptyRectangle>> _rectangle;

    std::unique_ptr<Text> _text;
};

template<DerivedFromBaseProcessDataStrategy TProcessData>
TextBox<TProcessData>::TextBox(std::string placeHolder) :
        DrawableComponent(), _placeHolder(std::move(placeHolder)), _processDataStrategy(std::make_unique<TProcessData>())
{}

template<DerivedFromBaseProcessDataStrategy TProcessData>
TextBox<TProcessData>::TextBox(const TextBox& other) :
    DrawableComponent(),
    _processDataStrategy(std::make_unique<TProcessData>()),
    _rectangle(other._rectangle->Clone()),
    _text(other._text->Clone())
{}

template<DerivedFromBaseProcessDataStrategy TProcessData>
TextBox<TProcessData>::~TextBox() noexcept
{
    TextBox<TProcessData>::Unsubscribe();
}

template<DerivedFromBaseProcessDataStrategy TProcessData>
void TextBox<TProcessData>::SetRectangle(std::unique_ptr<Rectangle<DrawEmptyRectangle>> rectangle)
{
    _rectangle = std::move(rectangle);
}

template<DerivedFromBaseProcessDataStrategy TProcessData>
void TextBox<TProcessData>::SetTextComponent(std::unique_ptr<Text> text)
{
    _text = std::move(text);

    _processDataStrategy->SetText(_text.get());
}

template <DerivedFromBaseProcessDataStrategy TProcessData>
void TextBox<TProcessData>::SetParentTransform(Transform* parentTransform)
{
    DrawableComponent::SetParentTransform(parentTransform);

    _rectangle->SetParentTransform(parentTransform);

    _text->SetParentTransform(parentTransform);
}

template<DerivedFromBaseProcessDataStrategy TProcessData>
bool TextBox<TProcessData>::CanBeSelected(const ImVec2& mousePosition)
{
    return !_isHidden &&
        Utilities::Boundaries::IsPositionInsideBoundaries(mousePosition, _parentTransform->position,
                _parentTransform->bottomRightPosition);
}

template<DerivedFromBaseProcessDataStrategy TProcessData>
void TextBox<TProcessData>::OnSelect()
{
    _processDataStrategy->StartProcessData();
}

template<DerivedFromBaseProcessDataStrategy TProcessData>
void TextBox<TProcessData>::OnUnselect()
{
    _processDataStrategy->StopProcessData();
}

template<DerivedFromBaseProcessDataStrategy TProcessData>
void TextBox<TProcessData>::Subscribe()
{
    SelectableManager::GetInstance().AddSelectable(this);
}

template<DerivedFromBaseProcessDataStrategy TProcessData>
void TextBox<TProcessData>::Unsubscribe()
{
    SelectableManager::GetInstance().RemoveSelectable(this);
}

template<DerivedFromBaseProcessDataStrategy TProcessData>
void TextBox<TProcessData>::Enable()
{
    BaseDisplay::Enable();

    Subscribe();

    _rectangle->Enable();

    _text->Enable();
}

template<DerivedFromBaseProcessDataStrategy TProcessData>
void TextBox<TProcessData>::Disable()
{
    BaseDisplay::Disable();

    Unsubscribe();

    _rectangle->Disable();

    _text->Disable();
}

template<DerivedFromBaseProcessDataStrategy TProcessData>
std::unique_ptr<TextBox<TProcessData>> TextBox<TProcessData>::Clone() const
{
    return std::make_unique<TextBox<TProcessData>>(*this);
}

template<DerivedFromBaseProcessDataStrategy TProcessData>
void TextBox<TProcessData>::Draw(ImDrawList* drawList)
{
    if (_isHidden)
    {
        return;
    }

    _rectangle->Draw(drawList);

    _text->Draw(drawList);
}
