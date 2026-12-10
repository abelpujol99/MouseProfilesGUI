#pragma once

#include "imgui.h"

class Transform
{
public:

    ImVec2 GetSize() const;

    ImVec2 position {0, 0};
    ImVec2 bottomRightPosition {0, 0};
};