#pragma once
#include <memory>

#include "InputHandler.h"
#include "Event/CodeValue.h"
#include "InputChain/Node.h"

class InputEventTrie
{
public:

    void AddChain(std::vector<CodeValue>&& chain, std::unique_ptr<InputHandler>&& inputHandler) const;

    [[nodiscard]] Node* GetNode(const std::vector<CodeValue>& chain) const;

    Node* GetRootNode() const;

private:

    std::unique_ptr<Node> _root {std::make_unique<Node>(0, nullptr, CodeValue{}, nullptr)};
};