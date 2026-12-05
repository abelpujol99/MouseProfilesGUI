#include "Input/InputEventTrie.h"

#include "Input/InputHandler.h"
#include "Command/ICommand.h"
#include "Command/HoldCommand.h"
#include "Input/InputChain/Node.h"

InputEventTrie::InputEventTrie() : _root(std::make_unique<Node>(0, nullptr, CodeValue{}, nullptr))
{}

InputEventTrie::InputEventTrie(InputEventTrie&& other) noexcept :
    _root(std::move(other._root))
{}

InputEventTrie& InputEventTrie::operator=(InputEventTrie&& other) noexcept
{
    if (this != &other)
    {
        _root = std::move(other._root);
    }

    return *this;
}

InputEventTrie::~InputEventTrie() = default;

void InputEventTrie::AddChain(std::vector<CodeValue>&& chain, std::unique_ptr<InputHandler>&& inputHandler) const
{
    Node* node {_root.get()};

    for (const CodeValue& codeValue : chain)
    {
        std::unordered_map<CodeValue, std::unique_ptr<Node>>& nodeChildren {node->children};

        if (!nodeChildren.contains(codeValue))
        {
            nodeChildren.emplace(codeValue, std::make_unique<Node>(node->depth + 1, node, codeValue, nullptr));
        }

        node = nodeChildren.at(codeValue).get();
    }

    node->inputHandler = std::move(inputHandler);
}

Node* InputEventTrie::GetNode(const std::vector<CodeValue>& chain) const
{
    Node* node {_root.get()};

    for (const CodeValue& codeValue : chain)
    {
        const std::unordered_map<CodeValue, std::unique_ptr<Node>>& nodeChildren {node->children};

        auto it {nodeChildren.find(codeValue)};

        if (it == nodeChildren.end())
        {
            return nullptr;
        }

        node = it->second.get();
    }

    return node;
}

Node* InputEventTrie::GetRootNode() const
{
    return _root.get();
}
