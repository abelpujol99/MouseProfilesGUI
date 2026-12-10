#include "MVP/View/BaseView.h"

#include "Managers/View/WindowManager.h"

BaseView::BaseView() : BaseDisplay()
{
    _onSizeChangeAction = WindowManager::GetInstance().SubscribeToSizeObserver([&](WindowSize size) {

        if (static_cast<int>(_transform.GetSize().x) == size.width && static_cast<int>(_transform.GetSize().y) == size.height) {
            return;
        }

        _transform.bottomRightPosition = {static_cast<float>(size.width), static_cast<float>(size.height)};

        UpdateRectDrawables();
    });
}

void BaseView::AddRectDrawable(std::unique_ptr<RectDrawable>&& rectDrawable)
{
    rectDrawable->SetParentTransform(&_transform);

    _rectDrawables.emplace_back(std::move(rectDrawable));
}

void BaseView::RemoveRectDrawable(RectDrawable* rectDrawable)
{
    auto itEnd {_rectDrawables.cend()};

    for (auto it{_rectDrawables.begin()}; it != itEnd;)
    {
        if (it->get() != rectDrawable)
        {
            ++it;
            continue;
        }

        it = _rectDrawables.erase(it);

        return;
    }
}

void BaseView::Enable()
{
    BaseDisplay::Enable();

    for (auto&& rectDrawable : _rectDrawables)
    {
        rectDrawable->Enable();
    }
}

void BaseView::Disable()
{
    BaseDisplay::Disable();

    for (auto&& rectDrawable : _rectDrawables)
    {
        rectDrawable->Disable();
    }
}

void BaseView::UpdateRectDrawables() const
{
    const auto itEnd{_rectDrawables.cend()};

    for (auto it{_rectDrawables.begin()}; it != itEnd; ++it)
    {
        (*it)->UpdateAttributes();
    }
}

void BaseView::Draw(ImDrawList* drawList)
{
    if (_isHidden)
    {
        return;
    }

    for (auto&& rectDrawable : _rectDrawables)
    {
        rectDrawable->Draw(drawList);
    }
}