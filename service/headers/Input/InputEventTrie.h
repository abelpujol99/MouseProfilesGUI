#pragma once
#include <memory>
#include <vector>

class InputHandler;
struct CodeValue;
struct Node;

class InputEventTrie
{
public:

    InputEventTrie();

    InputEventTrie(const InputEventTrie& other) = delete;
    InputEventTrie& operator=(const InputEventTrie& other) = delete;
    InputEventTrie(InputEventTrie&& other) noexcept;
    InputEventTrie& operator=(InputEventTrie&& other) noexcept;

    ~InputEventTrie();

    void AddChain(std::vector<CodeValue>&& chain, std::unique_ptr<InputHandler>&& inputHandler) const;

    [[nodiscard]] Node* GetNode(const std::vector<CodeValue>& chain) const;

    Node* GetRootNode() const;

private:

    std::unique_ptr<Node> _root;
};