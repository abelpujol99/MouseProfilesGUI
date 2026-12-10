#include "UI/Elements/Base/Transform.h"

ImVec2 Transform::GetSize() const
{
    return {bottomRightPosition.x - position.x, bottomRightPosition.y - position.y};
}
