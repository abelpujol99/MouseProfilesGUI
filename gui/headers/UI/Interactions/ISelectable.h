#pragma once

class ISelectable
{
public:

    virtual ~ISelectable() = default;

    virtual bool CanBeSelected(const ImVec2& mousePosition) = 0;

    virtual void OnSelect() = 0;

    virtual void OnUnselect() = 0;

    virtual void Subscribe() = 0;

    virtual void Unsubscribe() = 0;
};