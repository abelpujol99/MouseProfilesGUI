#pragma once
#include "Observer/IObserver.h"

#include <functional>
#include <list>
#include <memory>

template<typename T>
class ObserverSingleValue : public IObserver
{

	using TEventHandler = std::function<void(T)>;
	using TEventList = std::list<std::unique_ptr<TEventHandler>>;
	using TEventListIterator = typename TEventList::iterator;
	using TEventListConstIterator = typename TEventList::const_iterator;

	using TAction = std::function<T(T)>;

public:

	ObserverSingleValue();
	ObserverSingleValue(T data);
	ObserverSingleValue(TAction action);
	ObserverSingleValue(T data, TAction action);

	~ObserverSingleValue() override;

	void SetAction(TAction action);

	T GetValue() const;
	void SetValue(T data);

	TEventHandler* Subscribe(TEventHandler action);
	void Unsubscribe(TEventHandler*&& weakAction);
	void UnsubscribeAll() override;

private:

	T _data;
	TEventList _events;
	TAction _action;
};

template<typename T>
ObserverSingleValue<T>::ObserverSingleValue() : _action([](T data){return data;})
{}

template<typename T>
ObserverSingleValue<T>::ObserverSingleValue(T data) : _data(data), _action([](T data){return data;})
{}

template <typename T>
ObserverSingleValue<T>::ObserverSingleValue(TAction action) : _data({}), _action(action)
{}

template<typename T>
ObserverSingleValue<T>::ObserverSingleValue(T data, TAction action) : _data(data), _action(action)
{}

template <typename T>
ObserverSingleValue<T>::~ObserverSingleValue()
{
	ObserverSingleValue<T>::UnsubscribeAll();
}

template <typename T>
void ObserverSingleValue<T>::SetAction(TAction action)
{
	_action = action;
}

template <typename T>
T ObserverSingleValue<T>::GetValue() const
{
	return _data;
}

template <typename T>
void ObserverSingleValue<T>::SetValue(T data)
{
	_data = _action(data);

	TEventListConstIterator itEnd{_events.cend()};

	for (TEventListIterator it{_events.begin()}; it != itEnd; ++it)
	{
		(**it)(_data);
	}
}

template <typename T>
ObserverSingleValue<T>::TEventHandler* ObserverSingleValue<T>::Subscribe(TEventHandler action)
{
	std::unique_ptr<TEventHandler> uniqueAction {std::make_unique<TEventHandler>(action)};
	TEventHandler* actionPointer {uniqueAction.get()};
	_events.push_back(std::move(uniqueAction));
	return actionPointer;
}

template <typename T>
void ObserverSingleValue<T>::Unsubscribe(TEventHandler*&& action)
{
	if (action == nullptr)
	{
		return;
	}

	TEventListConstIterator itEnd {_events.cend()};

	for (TEventListIterator it {_events.begin()}; it != itEnd;)
	{
		if (it->get() != action)
		{
			++it;
			continue;
		}

		it = _events.erase(it);

		return;
	}
}

template <typename T>
void ObserverSingleValue<T>::UnsubscribeAll()
{
	_events.clear();
}