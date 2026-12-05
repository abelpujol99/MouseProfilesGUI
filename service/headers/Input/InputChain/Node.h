#pragma once
#include <memory>
#include <unordered_map>

#include "Event/CodeValue.h"
#include "Utilities/Defines/InputChainDefines.h"

class InputHandler;

struct Node
{
    Node(const Depth depth, Node* parent, CodeValue codeValue, std::unique_ptr<InputHandler> inputHandler);

    Node(const Node& other) = delete;
    Node& operator=(const Node& other) = delete;
    Node(Node&& other) noexcept;
    Node& operator=(Node&& other) = delete;

    Depth depth {0};

    const Node* parent {nullptr};

    bool isActive {false};

    bool isExecuting {false};

    bool hasBeenTriggered {false};

    CodeValue codeValue;

    std::unordered_map<CodeValue, std::unique_ptr<Node>> children;

    std::unique_ptr<InputHandler> inputHandler {nullptr};
};
