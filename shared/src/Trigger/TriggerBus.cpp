#include "Trigger/TriggerBus.h"

TriggerBus::~TriggerBus() noexcept
{
    UnsubscribeAll();
}

void TriggerBus::Trigger()
{
    TTriggerVectorConstIterator itEnd {_triggers.cend()};

    for (TTriggerVectorIterator it {_triggers.begin()}; it != itEnd; ++it)
    {
        (**it)();
    }
}

TriggerBus::TTrigger* TriggerBus::Subscribe(TTrigger&& action)
{
    std::unique_ptr<TTrigger> uniqueAction {std::make_unique<TTrigger>(action)};
    TTrigger* actionPointer {uniqueAction.get()};
    _triggers.push_back(std::move(uniqueAction));
    return actionPointer;
}

void TriggerBus::Unsubscribe(TTrigger*&& action)
{
    if (action == nullptr)
    {
        return;
    }

    TTriggerVectorConstIterator itEnd {_triggers.cend()};

    for (TTriggerVectorIterator it {_triggers.begin()}; it != itEnd;)
    {
        if (it->get() != action)
        {
            ++it;
            continue;
        }

        it = _triggers.erase(it);

        return;
    }
}

void TriggerBus::UnsubscribeAll()
{
    _triggers.clear();
}