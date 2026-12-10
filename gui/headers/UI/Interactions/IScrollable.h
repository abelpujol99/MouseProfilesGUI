#pragma once

class IScrollable
{
public:

    virtual ~IScrollable() = default;

    virtual bool CanBeScrolled(const ImVec2& mousePosition) = 0;

    virtual void Scroll(float scrollValue) = 0;
};