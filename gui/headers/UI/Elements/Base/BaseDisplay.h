#pragma once

#include "imgui.h"

#include "UI/Elements/Base/Transform.h"

class BaseDisplay
{
public:

    virtual ~BaseDisplay() = default;

    virtual void SetParentTransform(Transform* parentTransform);

    virtual void Enable();

    virtual void Disable();

    virtual void Draw(ImDrawList* drawList) = 0;

protected:

    BaseDisplay() = default;

    bool _isHidden;

    const Transform* _parentTransform;
};