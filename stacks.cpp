#include "Stacks.h"

using namespace std;

// creates a dynamic char array for the stack
CharStack::CharStack() {
    maxSize = 20;
    top = -1;
    arr = new char[maxSize];
}

// frees the char array when the stack goes out of scope
CharStack::~CharStack() {
    delete[] arr;
}

// doubles the char array size when it fills up
void CharStack::resize() {
    int newSize = maxSize * 2;
    char* temp = new char[newSize];
    for (int i = 0; i <= top; i++) {
        temp[i] = arr[i];
    }
    delete[] arr;
    arr = temp;
    maxSize = newSize;
}

void CharStack::push(char c) {
    if (top == maxSize - 1) {
        resize();
    }
    top++;
    arr[top] = c;
}

bool CharStack::pop(char& poppedChar) {
    if (isEmpty()) {
        return false;
    }
    poppedChar = arr[top];
    top--;
    return true;
}

bool CharStack::peek(char& topChar) {
    if (isEmpty()) {
        return false;
    }
    topChar = arr[top];
    return true;
}

bool CharStack::isEmpty() {
    return top == -1;
}

// creates a dynamic string array for the undo stack
StringStack::StringStack() {
    maxSize = 10;
    top = -1;
    arr = new string[maxSize];
}

// frees the string array so we dont leak memory
StringStack::~StringStack() {
    delete[] arr;
}

// doubles the string array size when more actions are pushed
void StringStack::resize() {
    int newSize = maxSize * 2;
    string* temp = new string[newSize];
    for (int i = 0; i <= top; i++) {
        temp[i] = arr[i];
    }
    delete[] arr;
    arr = temp;
    maxSize = newSize;
}

void StringStack::push(string action) {
    if (top == maxSize - 1) {
        resize();
    }
    top++;
    arr[top] = action;
}

bool StringStack::pop(string& poppedAction) {
    if (isEmpty()) {
        return false;
    }
    poppedAction = arr[top];
    top--;
    return true;
}

bool StringStack::peek(string& topAction) {
    if (isEmpty()) {
        return false;
    }
    topAction = arr[top];
    return true;
}

bool StringStack::isEmpty() {
    return top == -1;
}

// pushes opening brackets and checks that closing brackets match the top one
bool isBalanced(string code) {
    CharStack s;

    for (int i = 0; i < (int)code.length(); i++) {
        char ch = code[i];

        if (ch == '(' || ch == '[' || ch == '{') {
            s.push(ch);
        }
        else if (ch == ')' || ch == ']' || ch == '}') {
            char openBracket;
            if (!s.pop(openBracket)) {
                return false;
            }

            if ((openBracket == '(' && ch != ')') ||
                (openBracket == '[' && ch != ']') ||
                (openBracket == '{' && ch != '}')) {
                return false;
            }
        }
    }

    return s.isEmpty();
}