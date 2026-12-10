#include "UI/Elements/Base/RectDrawable.h"

#include "Managers/View/ResolutionManager.h"
#include "Utilities/Math.h"

RectDrawable::RectDrawable(RectDrawableData&& rectDrawableData) :
        BaseDisplay(), _anchors(std::move(rectDrawableData.anchors)), _pivot(std::move(rectDrawableData.pivot)),
        _relativePosition({ResolutionManager::GetInstance().AdaptWidth(rectDrawableData.relativePosition.x),
        ResolutionManager::GetInstance().AdaptHeight(rectDrawableData.relativePosition.y)}), _desiredSize(std::move(rectDrawableData.desiredSize))
{}

void RectDrawable::SetParentTransform(Transform* parentTransform)
{
    BaseDisplay::SetParentTransform(parentTransform);

    UpdatePosition();

    UpdateSize();

    UpdateRectDrawables();
}

void RectDrawable::SetAnchors(Anchors&& anchors)
{
    _anchors = anchors;

    UpdatePosition();

    UpdateSize();

    UpdateRectDrawables();
}

void RectDrawable::SetPivot(Pivot&& pivot)
{
    _pivot = pivot;

    UpdatePosition();

    UpdateRectDrawablesPosition();
}

void RectDrawable::SetRelativePosition(ImVec2&& relativePosition)
{
    _relativePosition = relativePosition;

    UpdatePosition();

    UpdateRectDrawables();
}

ImVec2 RectDrawable::GetRelativePosition() const
{
    return _relativePosition;
}

void RectDrawable::SetDesiredSize(ImVec2&& desiredSize)
{
    _desiredSize = desiredSize;

    UpdatePosition();

    UpdateSize();

    UpdateRectDrawables();
}

ImVec2 RectDrawable::GetSize() const
{
    return _transform.GetSize();
}

void RectDrawable::UpdatePosition()
{
    _transform.position = {CalculatePositionLeft(), CalculatePositionTop()};

    _transform.bottomRightPosition = {CalculatePositionRight(), CalculatePositionBottom()};

    auto itEnd {_drawableComponents.cend()};

    for (auto it {_drawableComponents.begin()}; it != itEnd; ++it)
    {
        (*it)->OnParentPositionUpdated();

        (*it)->OnParentBottomRightPositionUpdated();
    }
}

void RectDrawable::UpdateSize() const
{
    auto itEnd {_drawableComponents.cend()};

    for (auto it {_drawableComponents.begin()}; it != itEnd; ++it)
    {
        (*it)->OnParentSizeUpdated();
    }
}

void RectDrawable::UpdateAttributes()
{
    UpdatePosition();

    UpdateSize();

    UpdateRectDrawables();
}

void RectDrawable::AddRectDrawable(std::unique_ptr<RectDrawable>&& rectDrawable)
{
    if (rectDrawable.get() == this)
    {
        return;
    }

    rectDrawable->SetParentTransform(&_transform);

    _rectDrawables.insert(std::move(rectDrawable));
}

void RectDrawable::RemoveRectDrawable(RectDrawable* rectDrawable)
{
    auto itEnd {_rectDrawables.cend()};

    for (auto it {_rectDrawables.begin()}; it != itEnd; ++it)
    {
        if (it->get() != rectDrawable)
        {
            continue;
        }

        _rectDrawables.erase(it);

        return;
    }
}

void RectDrawable::RemoveRectDrawables()
{
    auto itEnd {_rectDrawables.cend()};

    for (auto it {_rectDrawables.begin()}; it != itEnd; ++it)
    {
        (*it)->RemoveRectDrawables();
    }

    _rectDrawables.clear();
}

void RectDrawable::AddDrawableComponent(DrawableComponent* drawableComponent)
{
    drawableComponent->SetParentTransform(&_transform);

    _drawableComponents.insert(drawableComponent);
}

void RectDrawable::RemoveDrawableComponent(DrawableComponent* drawableComponent)
{
    _drawableComponents.erase(drawableComponent);
}

void RectDrawable::RemoveDrawableComponents()
{
    _drawableComponents.clear();

    auto itEnd {_rectDrawables.cend()};

    for (auto it {_rectDrawables.begin()}; it != itEnd; ++it)
    {
        (*it)->RemoveDrawableComponents();
    }
}

void RectDrawable::Enable()
{
    BaseDisplay::Enable();

    EnableDrawables(_drawableComponents);

    EnableDrawables(_rectDrawables);
}

void RectDrawable::Disable()
{
    BaseDisplay::Disable();

    DisableDrawables(_drawableComponents);

    DisableDrawables(_rectDrawables);
}

void RectDrawable::UpdateRectDrawablesPosition()
{
    auto itEnd {_rectDrawables.cend()};

    for (auto it {_rectDrawables.begin()}; it != itEnd; ++it)
    {
        (*it)->UpdatePosition();

        (*it)->UpdateRectDrawablesPosition();
    }
}

void RectDrawable::UpdateRectDrawables()
{
    auto itEnd {_rectDrawables.cend()};

    for (auto it {_rectDrawables.begin()}; it != itEnd; ++it)
    {
        (*it)->UpdateAttributes();
    }
}

float RectDrawable::CalculatePositionLeft() const
{
    float parentSizeX {_parentTransform->GetSize().x};

    float startPoint {CalculateStartPoint(_parentTransform->position.x, parentSizeX, _anchors._min.x)};

    float relativePoint {CalculateRelativePoint(_relativePosition.x,
        -(_desiredSize.x / 2) * Utilities::Math::Absolute(_anchors._max.x - _anchors._min.x - 1))};

    float halfSize {CalculateSize(_desiredSize.x, parentSizeX, _anchors._max.x, _anchors._min.x) / 2};

    relativePoint += halfSize + halfSize * -(_pivot.GetXPivot() * 2);

    return startPoint + relativePoint;
}

float RectDrawable::CalculatePositionTop() const
{
    float parentSizeY {_parentTransform->GetSize().y};

    float startPoint {CalculateStartPoint(_parentTransform->position.y, parentSizeY, _anchors._min.y)};

    float relativePoint {CalculateRelativePoint(_relativePosition.y,
        -(_desiredSize.y / 2) * Utilities::Math::Absolute(_anchors._max.y - _anchors._min.y - 1))};

    float halfSize {CalculateSize(_desiredSize.y, parentSizeY, _anchors._max.y, _anchors._min.y) / 2};

    relativePoint += halfSize + halfSize * -(_pivot.GetYPivot() * 2);

    return startPoint + relativePoint;
}

float RectDrawable::CalculatePositionRight() const
{
    float parentSizeX {_parentTransform->GetSize().x};

    float startPoint {CalculateStartPoint(_parentTransform->bottomRightPosition.x, -parentSizeX, 1 - _anchors._max.x)};

    float relativePoint {CalculateRelativePoint(_relativePosition.x,
        (_desiredSize.x / 2) * Utilities::Math::Absolute(_anchors._max.x - _anchors._min.x - 1))};

    float halfSize {CalculateSize(_desiredSize.x, parentSizeX, _anchors._max.x, _anchors._min.x) / 2};

    relativePoint += halfSize + halfSize * -(_pivot.GetXPivot() * 2);

    return startPoint + relativePoint;
}

float RectDrawable::CalculatePositionBottom() const
{
    float parentSizeY {_parentTransform->GetSize().y};

    float startPoint {CalculateStartPoint(_parentTransform->bottomRightPosition.y, -parentSizeY, 1 - _anchors._max.y)};

    float relativePoint {CalculateRelativePoint(_relativePosition.y,
        (_desiredSize.y / 2) * Utilities::Math::Absolute(_anchors._max.y - _anchors._min.y - 1))};

    float halfSize {CalculateSize(_desiredSize.y, parentSizeY, _anchors._max.y, _anchors._min.y) / 2};

    relativePoint += halfSize + halfSize * -(_pivot.GetYPivot() * 2);

    return startPoint + relativePoint;
}

float RectDrawable::CalculateStartPoint(float parentPosition, float parentSize, float multiplier)
{
    return parentPosition + parentSize * multiplier;
}

float RectDrawable::CalculateRelativePoint(float relativePosition, float size)
{
    return relativePosition + size;
}

float RectDrawable::CalculateSize(float desiredSize, float parentSize, float maxAnchor, float minAnchor)
{
    float multiplier {maxAnchor - minAnchor};

    return desiredSize * Utilities::Math::Absolute(multiplier - 1) + parentSize * multiplier;
}

void RectDrawable::Draw(ImDrawList* drawList)
{
    if (_isHidden)
    {
        return;
    }

    DrawDrawables(_drawableComponents, drawList);

    DrawDrawables(_rectDrawables, drawList);
}