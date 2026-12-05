#pragma once

#include <functional>
#include <vector>
#include <memory>

class TriggerBus
{
    using TTrigger = std::function<void()>;
    
    using TTriggerVector = std::vector<std::unique_ptr<TTrigger>>;
    using TTriggerVectorIterator = typename TTriggerVector::iterator;
    using TTriggerVectorConstIterator = typename TTriggerVector::const_iterator;
    
public:
    
    TriggerBus() = default;
    ~TriggerBus() noexcept;

    void Trigger();
    
    TTrigger* Subscribe(TTrigger&& action);
    void Unsubscribe(TTrigger*&& action);
    void UnsubscribeAll();

private:

    TTriggerVector _triggers;

};