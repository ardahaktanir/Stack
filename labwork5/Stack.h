#pragma once

class Stack
{
private:
    static const int MAX = 500;
    int arr[MAX];
    int top;

public:
    Stack();
    bool isEmpty() const;
    bool isFull() const;
    void push(const int& val);
    int pop();
};
