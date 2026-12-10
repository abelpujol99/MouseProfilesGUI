#pragma once

#include <map>

#include "UI/Elements/Advanced/RecycleView/RecycleViewActions.h"
#include "UI/Elements/Base/RectDrawable.h"
#include "UI/Interactions/IScrollable.h"

#define SCROLL_MULTIPLIER 10

class RecycleView : public DrawableComponent, public IScrollable
{
public:

    RecycleView(uint8_t viewsPerRow, ImVec2&& marginBetweenViews, ImVec2&& rowsSize, uint8_t bufferRows,
        std::function<void(RectDrawable*)>&& addDefault, std::function<void()> removeLastView,
        RecycleViewActions&& devicesPresenterActions);

    ~RecycleView() noexcept override;

    void SetParentTransform(Transform* parentTransform) override;

    [[nodiscard]] bool CanBeScrolled(const ImVec2& mousePosition) override;

    void Scroll(float scrollValue) override;

    void SetCurrentScroll(float currentScroll);

    void SetIsFirstItemPresent(bool isFirstItemPresent);

    void SetIsLastItemPresent(bool isLastItemPresent);

    void Enable() override;

    void Disable() override;

    void Draw(ImDrawList* drawList) override;

private:

    void OnParentPositionUpdated() override;

    void OnParentBottomRightPositionUpdated() override;

    void OnParentSizeUpdated() override;

    void UpdateResizableDrawablesCount();

    void CreateRow(ImVec2&& lastRowPosition);

    void DeleteLastRow();

    void HandleMove();

    Transform _transform;

    uint8_t _viewsPerRowCount;

    ImVec2 _marginBetweenViews;

    ImVec2 _rowsSize;

    uint8_t _bufferRows;

    float _widthPerView;

    std::vector<std::unique_ptr<RectDrawable>> _rows;

    std::map<RectDrawable*, std::vector<RectDrawable*>> _viewsPerRow;

    float _currentScroll {0};

    bool _isFirstItemPresent {false};

    bool _isLastItemPresent {false};

    std::function<void(RectDrawable*)> _addDefault;

    std::function<void()> _removeLastViewComponents;

    RecycleViewActions _devicesPresenterActions;
};
