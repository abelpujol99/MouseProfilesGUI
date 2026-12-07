#pragma once
#include "BaseProcessDataStrategy.h"

#include <functional>
#include <memory>

class DisplayKey : public BaseProcessDataStrategy
{
public:

    ~DisplayKey() override = default;

    void StartProcessData() override;

    void StopProcessData() override;

private:

    std::function<void(const char*)>* _onKeyPressedAction {nullptr};

};