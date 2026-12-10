#include "Stack.h"
#include <iostream>
std::size_t Stack::objectCount = 0;
Stack::Stack() : top(nullptr), count(0)
{
    ++objectCount;
}
Stack::Stack(const Stack& other) : top(nullptr), count(0)
{
    ++objectCount;
    copyFrom(other);
}
Stack::~Stack()
{
    clear();
    --objectCount;
}
void Stack::copyFrom(const Stack& other)
{
    Node* last = nullptr;
    for (Node* current = other.top; current != nullptr; current = current->next)
    {
        Node* node = new Node{current->value, nullptr};
        if (last == nullptr)
        {
            top = node;
        } else
        {
            last->next = node;
        }
        last = node;
    }
    count = other.count;
}
void Stack::swap(Stack& other)
{
    Node* tmpTop = top;
    top = other.top;
    other.top = tmpTop;
    std::size_t tmpCount = count;
    count = other.count;
    other.count = tmpCount;
}
Stack& Stack::operator=(const Stack& other)
{
    if (this != &other)
    {
        Stack copy(other);
        swap(copy);
    }
    return *this;
}
bool Stack::operator==(const Stack& other) const
{
    if (count != other.count)
    {
        return false;
    }
    const Node* left = top;
    const Node* right = other.top;
    while (left != nullptr)
    {
        if (left->value != right->value)
        {
            return false;
        }
        left = left->next;
        right = right->next;
    }
    return true;
}
bool Stack::operator!=(const Stack& other) const
{
    return !(*this == other);
}
Stack& Stack::operator+=(Value value)
{
    push(value);
    return *this;
}
bool Stack::operator!() const
{
    return isEmpty();
}
void Stack::push(Value value)
{
    top = new Node{value, top};
    ++count;
}
bool Stack::pop(Value& outValue)
{
    if (top == nullptr)
    {
        return false;
    }
    Node* removed = top;
    outValue = removed->value;
    top = removed->next;
    delete removed;
    --count;
    return true;
}
bool Stack::peek(Value& outValue) const
{
    if (top == nullptr)
    {
        return false;
    }
    outValue = top->value;
    return true;
}
bool Stack::isEmpty() const
{
    return top == nullptr;
}
std::size_t Stack::size() const
{
    return count;
}
void Stack::clear()
{
    while (top != nullptr)
    {
        Node* removed = top;
        top = top->next;
        delete removed;
    }
    count = 0;
}
void Stack::print(std::ostream& out) const
{
    if (top == nullptr)
    {
        out << "[стек пуст]";
        return;
    }
    out << "[вершина] ";
    for (const Node* current = top; current != nullptr; current = current->next)
    {
        out << current->value << ' ';
    }
    out << "[низ]";
}
Stack::Value* Stack::toArray(std::size_t& outSize) const
{
    if (top == nullptr)
    {
        outSize = 1;
        Value* zeroArray = new Value[1];
        zeroArray[0] = 0;
        return zeroArray;
    }
    outSize = count;
    Value* result = new Value[count];
    std::size_t index = 0;
    for (const Node* current = top; current != nullptr; current = current->next)
    {
        result[index] = current->value;
        ++index;
    }
    return result;
}
std::size_t Stack::getObjectCount()
{
    return objectCount;
}
std::ostream& operator<<(std::ostream& out, const Stack& stack)
{
    stack.print(out);
    return out;
}