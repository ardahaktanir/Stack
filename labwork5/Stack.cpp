#include <iostream>
#include "Stack.h"

using namespace std;

Stack::Stack() : top(-1) {}
bool Stack::isEmpty() const
{
    if (top == -1)
        return 1;
    return 0;
}
bool Stack::isFull() const
{
    if (top >= MAX - 1)
        return 1;
    return 0;
}
void Stack::push(const int& val)
{
    if (isFull())
    {
        cout << "Stack is full.....";
        exit(0);
    }
    top++;
    arr[top] = val;
}

int Stack::pop()
{
    if (isEmpty())
    {
        cout << "Stack is empty.....";
        exit(0);
    }
    int e = arr[top];
    top--;
    return e;
}