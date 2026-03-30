#include <iostream>
#include "Stack.h"
#include "InfixToPostfix.h"

using namespace std;

int convertBinaryToInt(const char binString[])
{
    Stack s;
    int res = 0;

    for (int i = 0; binString[i] != '\0'; i++)
    {
        s.push(binString[i] - '0');
    }

    // 1001101 = 72
    int w = 0;
    while (!s.isEmpty())
    {
        int bit = s.pop();

        int power = 1;
        for (int i = 0; i < w; i++)
            power *= 2;

        res += bit * power;
        w++;
    }

    return res;
}

bool isOperator(const char* exp) {
    if (exp[0] == '+' || exp[0] == '*' || exp[0] == '-' || exp[0] == '/')
        return true;
    return false;
}

bool isOperand(const char* exp) {
    return (exp[0] >= '0' && exp[0] <= '9');
}

int postfix_calculator(char* exp) {
    Stack s;
    int result = 0;

    while (*exp != '\0') {

        if (*exp == ' ') {
            exp++;
            continue;
        }
        
        if (isOperand(exp)) {
            int num = 0;
            while (isOperand(exp)) {
                num = num * 10 + (*exp - '0');
                exp++;
            }
            s.push(num);
        }

        else if (isOperator(exp)) {
            char op = *exp;
            exp++;

            if (s.isEmpty()) {
                return false;
            }
            int oprnd2 = s.pop();

            if (s.isEmpty()) {
                return false;
            }
            int oprnd1 = s.pop();

            if (op == '+')
                result = oprnd1 + oprnd2;
            else if (op == '*')
                result = oprnd1 * oprnd2;
            else if (op == '-')
                result = oprnd1 - oprnd2;
            else if (op == '/')
                result = oprnd1 / oprnd2;

            s.push(result);
        }

        else {
            cout << "Invalid character!" << endl;
            return 0;
        }
    }

    if (s.isEmpty()) {
        cout << "No operand!" << endl;
        return 0;
    }

    int res = s.pop();

    return res;
}



int main()
{
    Stack s;
    s.push(12);
    s.push(3);
    s.push(33);
    while (!s.isEmpty())
        cout << s.pop() << endl;

    cout << "----------------------------" << endl;

    // Q1--> Converting Binary Number To Integer Number
    cout << "Binary sayi girin: ";
    char input[100];
    cin >> input;
    int sonuc = convertBinaryToInt(input);
    if (sonuc != -1)
        cout << input << " (binary) = " << sonuc << " (decimal)" << endl;

    // Q2--> Postfix Calculator
    char exp[200];
    int res;
    cout << "Enter postfix value you want to calculate: ";
    cin.ignore();
    cin.getline(exp, 200);
   
    if (postfix_calculator(exp) != 0) {
        res = postfix_calculator(exp);
        cout << "Infix -> " << res << endl;
    }

    // Q3--> Infix to Postfix
 
    // Test 1
    InfixToPostfix converter1;
    converter1.getInfix("A + B - C");
    converter1.showInfix();
    converter1.convertToPostfix();
    converter1.showPostfix();
    cout << endl;

    // Test 2
    InfixToPostfix converter2;
    converter2.getInfix("( A + B ) * C");
    converter2.showInfix();
    converter2.convertToPostfix();
    converter2.showPostfix();
    cout << endl;

    // Test 3
    InfixToPostfix converter3;
    converter3.getInfix("( A + B ) * ( C - D )");
    converter3.showInfix();
    converter3.convertToPostfix();
    converter3.showPostfix();
    cout << endl;

    // Test 4
    InfixToPostfix converter4;
    converter4.getInfix("A + ( ( B + C ) * ( E - F ) - G ) / ( H - I )");
    converter4.showInfix();
    converter4.convertToPostfix();
    converter4.showPostfix();
    cout << endl;

    // Test 5
    InfixToPostfix converter5;
    converter5.getInfix("A + B * ( C + D ) - E / F * G + H");
    converter5.showInfix();
    converter5.convertToPostfix();
    converter5.showPostfix();

    return 0;
}