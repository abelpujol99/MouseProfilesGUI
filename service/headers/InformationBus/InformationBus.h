#pragma once
#include <functional>
#include <memory>

template<typename T>
class InformationBus
{
    using TInformation = std::function<void(T)>;

    using TInformationVector = std::vector<std::unique_ptr<TInformation>>;
    using TInformationVectorIterator = typename TInformationVector::iterator;
    using TInformationVectorConstIterator = typename TInformationVector::const_iterator;

public:

    InformationBus() = default;
    ~InformationBus() noexcept;

    void SendInformation(T value);

    TInformation* Subscribe(TInformation&& action);
    void Unsubscribe(TInformation*&& action);
    void UnsubscribeAll();

private:

    TInformationVector _senders;
};

template <typename T>
InformationBus<T>::~InformationBus() noexcept
{
    UnsubscribeAll();
}

template <typename T>
void InformationBus<T>::SendInformation(T value)
{
    TInformationVectorConstIterator itEnd {_senders.cend()};

    for (TInformationVectorIterator it {_senders.begin()}; it != itEnd; ++it)
    {
        (**it)(value);
    }
}

template <typename T>
InformationBus<T>::TInformation* InformationBus<T>::Subscribe(TInformation&& action)
{
    std::unique_ptr<TInformation> uniqueAction {std::make_unique<TInformation>(action)};
    TInformation* actionPointer {uniqueAction.get()};
    _senders.push_back(std::move(uniqueAction));
    return actionPointer;
}

template <typename T>
void InformationBus<T>::Unsubscribe(TInformation*&& action)
{
    if (action == nullptr)
    {
        return;
    }

    TInformationVectorConstIterator itEnd {_senders.cend()};

    for (TInformationVectorIterator it {_senders.begin()}; it != itEnd;)
    {
        if (it->get() != action)
        {
            ++it;
            continue;
        }

        it = _senders.erase(it);

        return;
    }
}

template <typename T>
void InformationBus<T>::UnsubscribeAll()
{
    _senders.clear();
}
