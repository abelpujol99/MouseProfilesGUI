#pragma once
#include "IEventBus.h"

#include <functional>
#include <vector>
#include <memory>

template<typename T>
class SingleEventBus : public IEventBus
{
    using TEventHandler = std::function<void(T)>;
    using TEventList = std::vector<std::unique_ptr<TEventHandler>>;
    using TEventListIterator = typename TEventList::iterator;
    using TEventListConstIterator = typename TEventList::const_iterator;

    using TAction = std::function<T(T)>;

public:

    SingleEventBus();
    SingleEventBus(TAction action);

    ~SingleEventBus() override;

    void SetAction(TAction action);

    void SendValue(T data);

    TEventHandler* Subscribe(TEventHandler action);
    void Unsubscribe(TEventHandler*&& action);
    void UnsubscribeAll() override;

private:

    TEventList _events;
    TAction _action;
};

template <typename T>
SingleEventBus<T>::SingleEventBus() : _action([](T data){return data;})
{}

template <typename T>
SingleEventBus<T>::SingleEventBus(TAction action) : _action(action)
{}

template <typename T>
SingleEventBus<T>::~SingleEventBus()
{
    SingleEventBus<T>::UnsubscribeAll();
}

template <typename T>
void SingleEventBus<T>::SetAction(TAction action)
{
    _action = action;
}

template <typename T>
void SingleEventBus<T>::SendValue(T data)
{
    T value {_action(data)};

    TEventListConstIterator itEnd{_events.cend()};

    for (TEventListIterator it{_events.begin()}; it != itEnd; ++it)
    {
        (**it)(value);
    }
}

template <typename T>
SingleEventBus<T>::TEventHandler* SingleEventBus<T>::Subscribe(TEventHandler action)
{
    std::unique_ptr<TEventHandler> uniqueAction {std::make_unique<TEventHandler>(action)};
    TEventHandler* actionPointer {uniqueAction.get()};
    _events.push_back(std::move(uniqueAction));
    return actionPointer;
}

template <typename T>
void SingleEventBus<T>::Unsubscribe(TEventHandler*&& action)
{
    if (action == nullptr)
    {
        return;
    }

    TEventListConstIterator itEnd {_events.cend()};

    for (TEventListIterator it {_events.begin()}; it != itEnd; ++it)
    {
        if (it->get() != action)
        {
            continue;
        }
        _events.erase(it);
        return;
    }
}

template <typename T>
void SingleEventBus<T>::UnsubscribeAll()
{
    _events.clear();
}