#pragma once

#include <chrono>
#include <unordered_map>

#include "CodeUsings.h"
#include "DeviceUsings.h"
#include "TimeDefines.h"
#include "TimeUsings.h"
#include "Input/InputEventTrie.h"
#include "Utilities/Defines/InputChainDefines.h"

struct InputEvent;

class ChainsHandler
{

private:

    using CodeValueId = uint16_t;

    static constexpr Depth MaxDepth {10}; // Maximum length of chains, the reason is that we have 10 fingers
    static constexpr size_t NoIndex {std::numeric_limits<size_t>::max()};
    static constexpr Code NoCode {0xFFFF};

    static constexpr std::chrono::milliseconds RelativeInputTimeout {RELATIVE_INPUT_TIMEOUT}; //TODO Set by user
    static constexpr bool EnableOnRelease {false}; //TODO Set by user

    struct InputLists
    {
    private:

        struct ParentChildNode
        {
            const Node* parent;
            Node* child;
        };

    public:

        std::vector<ParentChildNode> canAdvance;
        std::vector<Node*> dependsOn;
    };

    struct Entry
    {
        int value;
        CodeValueId id;
    };

    struct ExpirableCode
    {
        Code code {0};
        int value {0};
        TimePoint deadline;
    };

public:

    ChainsHandler() = default;

    ChainsHandler(const ChainsHandler& other) = delete;
    ChainsHandler& operator=(const ChainsHandler& other) = delete;
    ChainsHandler(ChainsHandler&& other) noexcept;
    ChainsHandler& operator=(ChainsHandler&& other) noexcept;

    virtual ~ChainsHandler() = default;

    void OnChangeApplicationFocus();

    void RegisterInputEventTrie(InputEventTrie&& inputEventTrie);

    bool HandleInputEvent(const InputEvent& inputEvent);

    bool RemoveOutdatedRelativeInputs();

    void ExecuteChains(const DeviceId deviceId);

    void StopExecutingChains(const DeviceId deviceId);

private:

    void Build();

    static void CollectCodes(Node* node, std::unordered_map<CodeValue, CodeValueId>& ids, Code& maxCode);

    void Visit(Node* node, const std::unordered_map<CodeValue, CodeValueId>& ids);

    void CountCodesValues(const std::unordered_map<CodeValue, CodeValueId>& ids);

    void CreateEntries(const std::unordered_map<CodeValue, CodeValueId>& ids);

    size_t FindCodeIndex(const Code code) const;

    CodeValueId GetCodeValueId(size_t index, int value) const;

    bool AddCodeValue(const CodeValue codeValue);

    bool RemoveCode(const Code code);

    bool Refresh(const bool isRelease);

    Depth GetDeepestDepthWithAnActiveHandler() const;

    bool StopNotValidChains(const Depth deepestHandler);

    bool StartNewValidChains(const Depth deepestHandler, const bool isRelease);

    InputEventTrie _inputEventTrie;

    std::vector<InputLists> _inputLists;

    std::vector<Code> _codesIndex;

    std::vector<Entry> _entries;

    std::array<std::vector<Node*>, MaxDepth + 1> _handlers;

    std::array<unsigned int, MaxDepth + 1> _activeHandlers{};

    std::vector<Node*> _executing;

    std::vector<Node*> _stillRunning;

    std::vector<Node*> _validChains;

    std::vector<Node*> _notValidChains;

    std::vector<ExpirableCode> _expirableCodes;
};
