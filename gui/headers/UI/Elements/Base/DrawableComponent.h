#pragma once

#include "UI/Elements/Base/BaseDisplay.h"

class DrawableComponent : public BaseDisplay
{
public:

    ~DrawableComponent() override = default;

    virtual void OnParentPositionUpdated() {};

    virtual void OnParentBottomRightPositionUpdated() {};

    virtual void OnParentSizeUpdated() {};

protected:

    DrawableComponent() = default;

};