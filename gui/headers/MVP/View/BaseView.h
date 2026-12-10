#pragma once
#include <functional>
#include <memory>

#include "UI/Elements/Base/RectDrawable.h"

#include "Utilities/Structs/WindowSize.h"

class BaseView : public BaseDisplay
{
public:

    BaseView();

    ~BaseView() override = default;

    void AddRectDrawable(std::unique_ptr<RectDrawable>&& rectDrawable);

    void RemoveRectDrawable(RectDrawable* rectDrawable);

    void Enable() override;

    void Disable() override;

    void Draw(ImDrawList* drawList) override;

protected:

    Transform _transform;

private:

    void UpdateRectDrawables() const;


    std::function<void(WindowSize)>* _onSizeChangeAction {nullptr};

    std::vector<std::unique_ptr<RectDrawable>> _rectDrawables;
};

