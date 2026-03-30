#include "InfixToPostfix.h"
#include <iostream>

using namespace std;

InfixToPostfix::InfixToPostfix()
{
    infix[0] = '\0';
    postfix[0] = '\0';
}

void InfixToPostfix::getInfix(const char* exp)
{
    int i = 0;
    while (exp[i] != '\0' && i < MAX - 1)
    {
        infix[i] = exp[i];
        i++;
    }
    infix[i] = '\0';
}

void InfixToPostfix::showInfix()
{
    cout << "Infix Expression: " << infix << endl;
}

void InfixToPostfix::showPostfix()
{
    cout << "Postfix Expression: " << postfix << endl;
}

bool InfixToPostfix::isOperator(char sym)
{
    return (sym == '+' || sym == '-' || sym == '*' || sym == '/');
}

bool InfixToPostfix::precedence(char op1, char op2)
{
    int prec1 = 0, prec2 = 0;

    if (op1 == '+' || op1 == '-')
        prec1 = 1;
    else if (op1 == '*' || op1 == '/')
        prec1 = 2;

    if (op2 == '+' || op2 == '-')
        prec2 = 1;
    else if (op2 == '*' || op2 == '/')
        prec2 = 2;

    return (prec1 >= prec2);
}

void InfixToPostfix::convertToPostfix()
{
    Stack s;
    int postIdx = 0;
    int i = 0;

    while (infix[i] != '\0')
    {
        char sym = infix[i];

        if (sym == ' ')
        {
            i++;
            continue;
        }

        if ((sym >= 'A' && sym <= 'Z') || (sym >= 'a' && sym <= 'z') || (sym >= '0' && sym <= '9'))
        {
            postfix[postIdx++] = sym;
            postfix[postIdx++] = ' ';  
            i++;
        }

        else if (sym == '(')
        {
            s.push((int)'(');
            i++;
        }

        else if (sym == ')')
        {
            while (!s.isEmpty())
            {
                int top = s.pop();
                if (top == (int)'(')
                    break;
                postfix[postIdx++] = (char)top;
                postfix[postIdx++] = ' ';
            }
            i++;
        }

        else if (isOperator(sym))
        {
            while (!s.isEmpty())
            {
                int top = s.pop();
                
                if (top == (int)'(')
                {
                    s.push(top);
                    break;
                }

                if (isOperator((char)top) && precedence((char)top, sym))
                {
                    postfix[postIdx++] = (char)top;
                    postfix[postIdx++] = ' ';
                }
                else
                {
                    s.push(top);
                    break;
                }
            }
            s.push((int)sym);
            i++;
        }
        else
        {
            i++;
        }
    }

    while (!s.isEmpty())
    {
        int top = s.pop();
        if (top != (int)'(') 
        {
            postfix[postIdx++] = (char)top;
            postfix[postIdx++] = ' ';
        }
    }

    if (postIdx > 0 && postfix[postIdx - 1] == ' ')
        postIdx--;
    postfix[postIdx] = '\0';
}
