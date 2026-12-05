#pragma once
#include "Command/ICommand.h"

#include <vector>

#include "Event/InputEvent.h"

class Macro : public ICommand
{
public:

    Macro(std::vector<InputEvent>&& inputEvents);

    Macro(const Macro& other) = delete;
    Macro operator=(const Macro& other) = delete;
    Macro(Macro&& other) = delete;
    Macro operator=(Macro&& other) = delete;

    ~Macro() override = default;

    void Execute(const DeviceId deviceId) const override;

private:

    const std::vector<InputEvent> _inputEvents;
};
