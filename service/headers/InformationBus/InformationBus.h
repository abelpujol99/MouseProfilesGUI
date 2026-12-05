#pragma once
#include <functional>
#include <memory>

template<typename T>
class InformationBus
{
    using TInformation = std::function<void(T)>;

    using TInformationVector = std::vector<std::shared_ptr<TInformation>>;
    using TInformationVectorIterator = typename TInformationVector::iterator;
    using TInformationVectorConstIterator = typename TInformationVector::const_iterator;

public:

    InformationBus() = default;
    ~InformationBus() noexcept;

    void SendInformation(T value);

    std::weak_ptr<TInformation> Subscribe(TInformation&& action);
    void Unsubscribe(std::weak_ptr<TInformation>&& weakAction);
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
std::weak_ptr<typename InformationBus<T>::TInformation> InformationBus<T>::Subscribe(TInformation&& action)
{
    std::shared_ptr<TInformation> sharedAction {std::make_shared<TInformation>(action)};
    _senders.emplace_back(sharedAction);
    return sharedAction;
}

template <typename T>
void InformationBus<T>::Unsubscribe(std::weak_ptr<TInformation>&& weakAction)
{
    if (const auto action {weakAction.lock()})
    {
        TInformationVectorConstIterator itEnd {_senders.cend()};

        for (TInformationVectorIterator it {_senders.begin()}; it != itEnd;)
        {
            if (*it != action)
            {
                ++it;
                continue;
            }

            it = _senders.erase(it);

            return;
        }
    }
}

template <typename T>
void InformationBus<T>::UnsubscribeAll()
{
    _senders.clear();
}
