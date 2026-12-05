#include "Input/InputChain/Node.h"

#include "Command/ICommand.h"
#include "Command/HoldCommand.h"
#include "Input/InputHandler.h"

Node::Node(const Depth depth, Node* parent, CodeValue codeValue, std::unique_ptr<InputHandler> inputHandler) :
    depth(depth), parent(parent), codeValue(codeValue), inputHandler(std::move(inputHandler))
{}

Node::Node(Node&& other) noexcept :
    depth(std::move(other.depth)),
    parent(std::move(other.parent)),
    codeValue(std::move(other.codeValue)),
    inputHandler(std::move(other.inputHandler))
{}