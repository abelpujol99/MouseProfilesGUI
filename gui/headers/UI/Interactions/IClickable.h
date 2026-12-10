#pragma once

class IClickable
{
public:

    virtual ~IClickable() = default;

    virtual bool CanBeClicked(const ImVec2& mousePosition) const = 0;

    virtual void Click() = 0;

    virtual void Subscribe() = 0;

    virtual void Unsubscribe() = 0;

};