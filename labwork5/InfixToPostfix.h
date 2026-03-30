#pragma once
#include <iostream>
#include "Stack.h"

class InfixToPostfix
{
private:
    static const int MAX = 500;
    char infix[MAX];
    char postfix[MAX];

    bool precedence(char op1, char op2);

    bool isOperator(char sym);

public:
    InfixToPostfix();
    
    void getInfix(const char* exp);

    void showInfix();

    void showPostfix();

    void convertToPostfix();
};
