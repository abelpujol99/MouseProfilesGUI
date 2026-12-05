#include "Input/InputEventTrie.h"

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
