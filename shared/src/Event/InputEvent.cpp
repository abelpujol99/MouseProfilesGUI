#include "Event/InputEvent.h"

InputEvent::InputEvent(uint8_t type, Code code, int value) :
    type(type), code(code), value(value)
{}

InputEvent::InputEvent(TimePoint timePoint, uint8_t type, unsigned short code, int value) :
    timePoint(timePoint), type(type), code(code), value(value)
{}

CodeValue InputEvent::GetCodeValue() const
{
    return {code, value};
}
