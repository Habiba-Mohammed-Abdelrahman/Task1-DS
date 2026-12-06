
#include <iostream>
#include <string>
using namespace std;

class Stack {
private:
    char arr[100];
    int topIndex;

public:
    Stack() {
        topIndex = -1;
    }

    bool isEmpty() {
        return topIndex == -1;
    }

    void push(char value) {
        if (topIndex < 99) {
            arr[++topIndex] = value;
        }
    }

    char pop() {
        if (!isEmpty()) {
            return arr[topIndex--];
        }
        return '\0';
    }

    char peek() {
        if (!isEmpty()) {
            return arr[topIndex];
        }
        return '\0';
    }

    int precedence(char op) {
        if (op == '^')
            return 3;
        else if (op == '*' || op == '/')
            return 2;
        else if (op == '+' || op == '-')
            return 1;

        return 0;
    }

    string infixToPostfix(string infix) {
        string postfix = "";

        for (int i = 0; i < infix.length(); i++) {
            char ch = infix[i];

            if ((ch >= 'A' && ch <= 'Z') ||
                (ch >= 'a' && ch <= 'z') ||
                (ch >= '0' && ch <= '9')) {

                postfix += ch;
            }

            else if (ch == '(') {
                push(ch);
            }

            else if (ch == ')') {
                while (!isEmpty() && peek() != '(') {
                    postfix += pop();
                }

                if (!isEmpty()) {
                    pop();
                }
            }

            else {
                while (!isEmpty() && peek() != '(' &&
                    (precedence(peek()) > precedence(ch) ||
                        (precedence(peek()) == precedence(ch) && ch != '^'))) {

                    postfix += pop();
                }

                push(ch);
            }
        }

        while (!isEmpty()) {
            postfix += pop();
        }

        return postfix;
    }
};

int main() {
    Stack s;
    string expression;

    cout << "Enter Infix Expression: ";
    cin >> expression;

    cout << "Postfix Expression: "
        << s.infixToPostfix(expression);

    return 0;
}
