#ifndef STACK_H
#define STACK_H
#include <cstddef>
#include <iostream>
class Stack
{
public:
    using Value = int;
    Stack();
    Stack(const Stack& other);
    ~Stack();
    Stack& operator=(const Stack& other);
    bool operator==(const Stack& other) const;
    bool operator!=(const Stack& other) const;
    Stack& operator+=(Value value);
    bool operator!() const;
    void push(Value value);
    bool pop(Value& outValue);
    bool peek(Value& outValue) const;
    bool isEmpty() const;
    std::size_t size() const;
    void clear();
    void print(std::ostream& out) const;
    Value* toArray(std::size_t& outSize) const;
    static std::size_t getObjectCount();
private:
    struct Node
    {
        Value value;
        Node* next;
    };
    void copyFrom(const Stack& other);
    void swap(Stack& other);
    Node* top;
    std::size_t count;
    static std::size_t objectCount;
};
std::ostream& operator<<(std::ostream& out, const Stack& stack);
#endif