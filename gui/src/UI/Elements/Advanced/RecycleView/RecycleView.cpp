#include "UI/Elements/Advanced/RecycleView/RecycleView.h"

#include <cmath>

#include "AnchorsDefines.h"
#include "PivotDefines.h"
#include "Factory/DrawableFactory.h"
#include "Managers/Gestures/ScrollableManager.h"
#include "Utilities/Math.h"
#include "Utilities/UI/Boundaries.h"

RecycleView::RecycleView(uint8_t viewsPerRow, ImVec2&& marginBetweenViews, ImVec2&& rowsSize, uint8_t bufferRows,
    std::function<void(RectDrawable*)>&& addDefault, std::function<void()> removeLastView,
    RecycleViewActions&& devicesPresenterActions) :
        DrawableComponent(), _viewsPerRowCount(viewsPerRow), _marginBetweenViews({marginBetweenViews.x / _viewsPerRowCount, marginBetweenViews.y}),
        _rowsSize(std::move(rowsSize)), _bufferRows(bufferRows * 2), _widthPerView(1 / static_cast<float>(_viewsPerRowCount)),
        _addDefault(std::move(addDefault)), _removeLastViewComponents(std::move(removeLastView)), _devicesPresenterActions(std::move(devicesPresenterActions))
{
    CreateRow({0, -(_rowsSize.y + _marginBetweenViews.y)});

    for (uint8_t i {1}; i < _bufferRows; ++i)
    {
        CreateRow(_rows.back()->GetRelativePosition());
    }
}

RecycleView::~RecycleView() noexcept
{
    RecycleView::Disable();
}

void RecycleView::SetParentTransform(Transform* parentTransform)
{
    DrawableComponent::SetParentTransform(parentTransform);

    UpdateResizableDrawablesCount();
}

void RecycleView::OnParentPositionUpdated()
{
    _transform.position = _parentTransform->position;

    for (auto&& row : _rows)
    {
        row->UpdateAttributes();
    }
}

void RecycleView::OnParentBottomRightPositionUpdated()
{
    _transform.bottomRightPosition = _parentTransform->bottomRightPosition;

    for (auto&& row : _rows)
    {
        row->UpdateAttributes();
    }
}

void RecycleView::OnParentSizeUpdated()
{
    _devicesPresenterActions.ExecuteOnUpdateSize(_transform.GetSize().y);

    for (auto&& row : _rows)
    {
        row->UpdateAttributes();
    }

    UpdateResizableDrawablesCount();
}

void RecycleView::UpdateResizableDrawablesCount()
{
    float parentSizeY {_parentTransform->GetSize().y};

    int slots {_bufferRows};

    float availableSlots {std::ceil(parentSizeY / _rowsSize.y + _marginBetweenViews.y * 2)};

    if (!std::isnan(availableSlots))
    {
        slots += static_cast<int>(availableSlots);
    }

    int difference {static_cast<int>(slots - _rows.size())};

    if (difference > 0)
    {
        _rows.reserve(_rows.size() + difference);

        for (int i {0}; i < difference; ++i)
        {
            CreateRow(_rows.back()->GetRelativePosition());
        }
    }
    else if (difference < 0)
    {
        difference = Utilities::Math::Absolute(difference);

        for (int i {0}; i < difference; ++i)
        {
            DeleteLastRow();
        }
        _rows.shrink_to_fit();
    }

    _devicesPresenterActions.ExecuteOnUpdateRowsCount(_rows.size() * _viewsPerRowCount);
}

void RecycleView::CreateRow(ImVec2&& lastRowPosition)
{
    std::unique_ptr<RectDrawable> row {std::make_unique<RectDrawable>(RectDrawableData{ANCHORS_TOP_STRETCH, PIVOT_TOP_CENTER,
        {lastRowPosition.x, lastRowPosition.y + _rowsSize.y}, {_rowsSize.x, _rowsSize.y}})};

    _viewsPerRow.emplace(row.get(), std::vector<RectDrawable*>{});

    for (uint8_t i {0}; i < _viewsPerRowCount; ++i)
    {
        std::unique_ptr<RectDrawable> view {std::make_unique<RectDrawable>(RectDrawableData{
            Anchors{{i * _widthPerView + _marginBetweenViews.x, _marginBetweenViews.y},
                {(i + 1) * _widthPerView - _marginBetweenViews.x, 1 - _marginBetweenViews.y}}, PIVOT_MIDDLE_CENTER,
                {0, 0}, {0, 0}})};

        _addDefault(view.get());

        _viewsPerRow.at(row.get()).push_back(view.get());

        row->AddRectDrawable(std::move(view));
    }

    row->SetParentTransform(&_transform);

    row->Enable();

    _rows.push_back(std::move(row));
}

void RecycleView::DeleteLastRow()
{
    _viewsPerRow.erase(_rows.back().get());

    _rows.pop_back();

    for (uint8_t i{0}; i < _viewsPerRowCount; ++i)
    {
        _removeLastViewComponents();
    }
}

void RecycleView::Enable()
{
    BaseDisplay::Enable();

    ScrollableManager::GetInstance().AddScrollable(this);

    for (auto&& row : _rows)
    {
        row->Enable();
    }
}

void RecycleView::Disable()
{
    BaseDisplay::Disable();

    ScrollableManager::GetInstance().RemoveScrollable(this);

    for (auto&& row : _rows)
    {
        row->Disable();
    }
}

bool RecycleView::CanBeScrolled(const ImVec2& mousePosition)
{
    return !_isHidden &&
        Utilities::Boundaries::IsPositionInsideBoundaries(mousePosition, _parentTransform->position,
                _parentTransform->bottomRightPosition);
}

void RecycleView::Scroll(float scrollValue)
{
    scrollValue *= SCROLL_MULTIPLIER;

    _devicesPresenterActions.ExecuteOnScroll(-scrollValue);
}

void RecycleView::SetCurrentScroll(float currentScroll)
{
    _currentScroll = currentScroll;

    HandleMove();
}

void RecycleView::SetIsFirstItemPresent(bool isFirstItemPresent)
{
    _isFirstItemPresent = isFirstItemPresent;
}

void RecycleView::SetIsLastItemPresent(bool isLastItemPresent)
{
    _isLastItemPresent = isLastItemPresent;
}

void RecycleView::HandleMove()
{
    const uint8_t halfBufferSlots {static_cast<uint8_t>(_bufferRows / 2)};

    const float upperBound {-_rowsSize.y * halfBufferSlots};

    const float lowerBound {_transform.GetSize().y + _rowsSize.y * halfBufferSlots};

    const size_t rowsCount {_rows.size()};

    const float jumpDistance {_rowsSize.y * rowsCount};

    for (size_t i{0}; i < rowsCount; ++i)
    {
        RectDrawable* row {_rows[i].get()};

        float newYPosition {i * _rowsSize.y - _currentScroll};

        if (newYPosition > lowerBound && _isFirstItemPresent)
        {
            row->SetRelativePosition({0, newYPosition});
            continue;
        }

        newYPosition -= upperBound;

        newYPosition = std::fmod(newYPosition, jumpDistance);

        if (newYPosition < 0)
        {
            newYPosition += jumpDistance;
        }

        newYPosition += upperBound;

        row->SetRelativePosition({0, newYPosition});
    }
}

void RecycleView::Draw(ImDrawList* drawList)
{
    if (_isHidden)
    {
        return;
    }

    for (auto&& row : _rows)
    {
        row->Draw(drawList);
    }
}