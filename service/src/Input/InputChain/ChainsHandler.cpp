#include "Input/InputChain/ChainsHandler.h"

#include <ranges>
#include <linux/input-event-codes.h>

#include "Event/InputEvent.h"
#include "Input/InputHandler.h"
#include "Input/InputChain/Node.h"

ChainsHandler::ChainsHandler(ChainsHandler&& other) noexcept :
    _inputEventTrie(std::move(other._inputEventTrie)),
    _inputLists(std::move(other._inputLists)),
    _codesIndex(std::move(other._codesIndex)),
    _entries(std::move(other._entries)),
    _handlers(std::move(other._handlers)),
    _activeHandlers(std::move(_activeHandlers)),
    _executing(std::move(other._executing)),
    _stillRunning(std::move(other._stillRunning)),
    _validChains(std::move(other._validChains)),
    _notValidChains(std::move(other._notValidChains))
{}

ChainsHandler& ChainsHandler::operator=(ChainsHandler&& other) noexcept
{
    if (this != &other)
    {
        _inputEventTrie = std::move(other._inputEventTrie);
        _inputLists = std::move(other._inputLists);
        _codesIndex = std::move(other._codesIndex);
        _entries = std::move(other._entries);
        _handlers = std::move(other._handlers);
        _activeHandlers = std::move(other._activeHandlers);
        _executing = std::move(other._executing);
        _stillRunning = std::move(other._stillRunning);
        _validChains = std::move(other._validChains);
        _notValidChains = std::move(other._notValidChains);
    }

    return *this;
}

void ChainsHandler::OnChangeApplicationFocus()
{
    //TODO POPULATE ALL SUB PROFILE CODES

    //TODO CATCH ON APPLICATION FOCUS FOR EACH LINUX ENVIRONMENT

    //TODO READ CONFIG FILE

    /*_allSubProfilesCodes.clear();

    std::forward_list<Code> codes;

    //codes.emplace_front(8); //SCROLL
    codes.emplace_front(32); //LEFT TILT
    codes.emplace_front(64); //RIGHT TILT
    codes.emplace_front(80); //HIDDEN BUTTON
    codes.emplace_front(81); //TASK BUTTON
    codes.emplace_front(82); //BACK BUTTON
    codes.emplace_front(84); //FORWARD BUTTON
    codes.emplace_front(275); //SIDE BUTTON
    codes.emplace_front(276); //EXTRA BUTTON

    _allSubProfilesCodes.try_emplace(0, codes);

    codes.clear();

    codes.emplace_front(272); //LEFT BUTTON
    codes.emplace_front(273); //RIGHT BUTTON
    codes.emplace_front(275); //SIDE BUTTON

    _allSubProfilesCodes.try_emplace(1, codes);*/
}

void ChainsHandler::RegisterInputEventTrie(InputEventTrie&& inputEventTrie)
{
    _inputEventTrie = std::move(inputEventTrie);

    for (Node* node : _executing)
    {
        //node->inputHandler->Release();
        //TODO EXECUTE RELEASE OF ON GOING NODES
    }

    _executing.clear();
    _stillRunning.clear();
    _validChains.clear();
    _notValidChains.clear();
    _expirableCodes.clear();
    _activeHandlers.fill(0);
    _handlers = {};

    Build();

    _inputEventTrie.GetRootNode()->isActive = true;

    size_t numberOfHandlers{0};

    for (auto&& depthHandlers : _handlers)
    {
        numberOfHandlers += depthHandlers.size();
    }

    _executing.reserve(numberOfHandlers);
    _stillRunning.reserve(numberOfHandlers);
    _validChains.reserve(numberOfHandlers);
    _notValidChains.reserve(numberOfHandlers);
}

bool ChainsHandler::HandleInputEvent(const InputEvent& inputEvent)
{
    const size_t codeIndex {FindCodeIndex(inputEvent.code)};

    if (codeIndex == NoIndex)
    {
        return false;
    }

    if (inputEvent.value == 0)
    {
        return RemoveCode(inputEvent.code);
    }

    if (GetCodeValueId(codeIndex, inputEvent.value) == NoCode)
    {
        return false;
    }

    const CodeValue codeValue {inputEvent.GetCodeValue()};

    bool isRelative;

#ifdef __linux__

    isRelative = inputEvent.type == EV_REL;

#elif defined(__WIN32)

    isRelative = false //TODO

#endif

    if (!isRelative)
    {
        return AddCodeValue(codeValue);
    }

    const TimePoint deadline {inputEvent.timePoint + RelativeInputTimeout};

    for (auto&& expirableCode : _expirableCodes)
    {
        if (expirableCode.code != codeValue.code)
        {
            continue;
        }

        if (expirableCode.value == codeValue.value)
        {
            expirableCode.deadline = deadline;
            return false;
        }

        expirableCode.value = codeValue.value;
        expirableCode.deadline = deadline;

        return RemoveCode(codeValue.code) | AddCodeValue(codeValue);
    }

    _expirableCodes.emplace_back(codeValue.code, codeValue.value, deadline);

    return AddCodeValue(codeValue);
}

bool ChainsHandler::AddCodeValue(const CodeValue codeValue)
{
    const size_t codeIndex {FindCodeIndex(codeValue.code)};

    if (codeIndex == NoIndex)
    {
        return false;
    }

    const CodeValueId id {GetCodeValueId(codeIndex, codeValue.value)};

    if (id == NoCode)
    {
        return false;
    }

    for (auto&& [parent, child] : _inputLists.at(id).canAdvance)
    {
        if (!parent->isActive || child->isActive)
        {
            continue;
        }

        child->isActive = true;

        if (child->inputHandler == nullptr)
        {
            continue;
        }

        ++_activeHandlers.at(child->depth);
    }

    return Refresh(false);
}

bool ChainsHandler::RemoveCode(const Code code)
{
    size_t codeIndex {FindCodeIndex(code)};

    if (codeIndex == NoIndex)
    {
        return false;
    }

    for (Code i{_codesIndex.at(code)}; i < _codesIndex.at(code + 1); ++i, ++codeIndex)
    {
        for (Node* node : _inputLists.at(_entries.at(codeIndex).id).dependsOn)
        {
            node->hasBeenTriggered = false;

            if (!node->isActive)
            {
                continue;
            }

            node->isActive = false;

            if (node->inputHandler == nullptr)
            {
                continue;
            }

            --_activeHandlers.at(node->depth);
        }
    }

    return Refresh(true);
}

bool ChainsHandler::RemoveOutdatedRelativeInputs()
{
    bool changed {false};

    const TimePoint now{SystemClock::now()};

    for (size_t i{0}; i < _expirableCodes.size();)
    {
        ExpirableCode& expirableCode {_expirableCodes.at(i)};

        if (expirableCode.deadline > now)
        {
            ++i;
            continue;
        }

        const Code code {expirableCode.code};

        expirableCode = _expirableCodes.back();
        _expirableCodes.pop_back();
        changed |= RemoveCode(code);
    }

    return changed;
}

void ChainsHandler::ExecuteChains(const DeviceId deviceId)
{
    for (auto&& node : _validChains)
    {
        node->inputHandler->Press(deviceId);
    }

    _validChains.clear();
}

void ChainsHandler::StopExecutingChains(const DeviceId deviceId)
{
    for (auto&& node : _notValidChains)
    {
        node->inputHandler->Release(deviceId);
    }

    _notValidChains.clear();
}

void ChainsHandler::Build()
{
    std::unordered_map<CodeValue, CodeValueId> ids;

    Code maxCode {0};

    Node* rootNode {_inputEventTrie.GetRootNode()};

    CollectCodes(rootNode, ids, maxCode);

    _inputLists.assign(ids.size(), InputLists{});

    _codesIndex.assign(static_cast<size_t>(maxCode) + 2, 0);

    CountCodesValues(ids);

    _entries.assign(ids.size(), Entry{});

    CreateEntries(ids);

    Visit(rootNode, ids);
}

void ChainsHandler::CollectCodes(Node* node, std::unordered_map<CodeValue, CodeValueId>& ids, Code& maxCode)
{
    for (auto&& [codeValue, childNode] : node->children)
    {
        ids.try_emplace(codeValue, static_cast<CodeValueId>(ids.size()));
        maxCode = std::max(maxCode, codeValue.code);
        CollectCodes(childNode.get(), ids, maxCode);
    }
}

void ChainsHandler::Visit(Node* node, const std::unordered_map<CodeValue, CodeValueId>& ids)
{
    if (node->inputHandler != nullptr)
    {
        _handlers.at(node->depth).push_back(node);
    }

    for (auto&& [codeValue, child] : node->children)
    {
        Node* childPointer {child.get()};

        _inputLists[ids.at(codeValue)].canAdvance.push_back({.parent = node, .child = childPointer});
        Visit(childPointer, ids);
    }

    const Node* parent{node};

    while (parent->parent != nullptr)
    {
        _inputLists.at(ids.at(parent->codeValue)).dependsOn.push_back(node);

        parent = parent->parent;
    }
}

void ChainsHandler::CountCodesValues(const std::unordered_map<CodeValue, CodeValueId>& ids)
{
    for (auto&& codeValue : ids | std::views::keys)
    {
        ++_codesIndex.at(codeValue.code + 1);
    }

    for (size_t i {1}; i < _codesIndex.size(); ++i)
    {
        _codesIndex.at(i) += _codesIndex.at(i - 1);
    }
}

void ChainsHandler::CreateEntries(const std::unordered_map<CodeValue, CodeValueId>& ids)
{
    std::vector<Code> tempCodesIndex(_codesIndex.begin(), _codesIndex.end() - 1);

    for (auto&& [codeValue, id] : ids)
    {
        _entries.at(tempCodesIndex.at(codeValue.code)++) = {.value = codeValue.value, .id = id};
    }
}

size_t ChainsHandler::FindCodeIndex(const Code code) const
{
    const size_t index {_codesIndex.at(code)};

    if (index == _codesIndex.at(code + 1))
    {
        return NoIndex;
    }

    return index;
}

ChainsHandler::CodeValueId ChainsHandler::GetCodeValueId(size_t index, int value) const
{
    if (index == NoIndex)
    {
        return NoCode;
    }

    if (_entries.at(index).value == value)
    {
        return _entries.at(index).id;
    }

    return _entries.at(index + 1).id;
}

bool ChainsHandler::Refresh(const bool isRelease)
{
    Depth deepestHandler {GetDeepestDepthWithAnActiveHandler()};

    _stillRunning.clear();

    bool changed {StopNotValidChains(deepestHandler)};

    changed |= StartNewValidChains(deepestHandler, isRelease);

    _executing.swap(_stillRunning);

    return changed;
}

Depth ChainsHandler::GetDeepestDepthWithAnActiveHandler() const
{
    Depth deepest {0};

    for (int i {MaxDepth}; i > 0 && deepest == 0; --i)
    {
        if (_activeHandlers.at(i) == 0)
        {
            continue;
        }

        deepest = i;
    }

    return deepest;
}

bool ChainsHandler::StopNotValidChains(const Depth deepestHandler)
{
    bool changed {false};

    for (Node* node : _executing)
    {
        if (node->isActive && node->depth == deepestHandler)
        {
            _stillRunning.push_back(node);
            continue;
        }

        node->isExecuting = false;
        _notValidChains.push_back(node);
        changed = true;
    }

    return changed;
}

bool ChainsHandler::StartNewValidChains(const Depth deepestHandler, const bool isRelease)
{
    if (deepestHandler == 0)
    {
        return false;
    }

    bool changed {false};

    for (Node* node : _handlers.at(deepestHandler))
    {
        if (!node->isActive || node->isExecuting || (node->hasBeenTriggered && !(isRelease && EnableOnRelease)))
        {
            continue;
        }

        node->isExecuting = true;
        node->hasBeenTriggered = true;
        _stillRunning.push_back(node);
        _validChains.push_back(node);
        changed = true;
    }

    return changed;
}

