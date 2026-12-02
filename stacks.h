#ifndef STACKS_H
#define STACKS_H

#include <string>

// stack of chars for checking brackets and parentheses
class CharStack {
private:
    char* arr;
    int maxSize;
    int top;

    void resize();

public:
    CharStack();
    ~CharStack();

    void push(char c);
    bool pop(char& poppedChar);
    bool peek(char& topChar);
    bool isEmpty();
};

// stack of strings for tracking actions we can undo
class StringStack {
private:
    std::string* arr;
    int maxSize;
    int top;

    void resize();

public:
    StringStack();
    ~StringStack();

    void push(std::string action);
    bool pop(std::string& poppedAction);
    bool peek(std::string& topAction);
    bool isEmpty();
};

bool isBalanced(std::string code);

#endif