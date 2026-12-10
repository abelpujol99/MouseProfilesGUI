#include "UI/Elements/Base/BaseDisplay.h"

void BaseDisplay::SetParentTransform(Transform* parentTransform)
{
    _parentTransform = parentTransform;
}

void BaseDisplay::Enable()
{
    _isHidden = false;
}

void BaseDisplay::Disable()
{
    _isHidden = true;
}