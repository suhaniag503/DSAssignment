#include <iostream>
#include <string>
using namespace std;

struct StackNode {
    char data;
    StackNode *next;
    StackNode(char d) : data(d), next(nullptr) {}
};

class CharStack {
    StackNode *topNode;
public:
    CharStack() : topNode(nullptr) {}

    void push(char c) {
        StackNode *n = new StackNode(c);
        n->next = topNode;
        topNode = n;
    }
    char pop() {
        if (!topNode) return '\0';
        char d = topNode->data;
        StackNode *tmp = topNode;
        topNode = topNode->next;
        delete tmp;
        return d;
    }
    char top() {
        if (!topNode) return '\0';
        return topNode->data;
    }
    bool empty() {
        return topNode == nullptr;
    }
    // Show contents (top at right)
    std::string stackStr() {
        string str = "";
        for (StackNode *p = topNode; p; p = p->next)
            str = p->data + str;
        return str;
    }
    ~CharStack() {
        while (topNode)
            pop();
    }
};

int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}
bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

void infixToPostfix(const string &infix) {
    CharStack opStack;
    string postfix = "";

    cout << "Step\tChar\tStack\t\tPostfix\n";
    cout << "-----------------------------------------\n";
    int step = 1;

    for (char c : infix) {
        cout << step++ << '\t' << c << "\t";
        if (isalnum(c)) {
            postfix += c;
            cout << opStack.stackStr() << "\t\t" << postfix << endl;
        }
        else if (c == '(') {
            opStack.push(c);
            cout << opStack.stackStr() << "\t\t" << postfix << endl;
        }
        else if (c == ')') {
            while (!opStack.empty() && opStack.top() != '(') {
                postfix += opStack.pop();
            }
            if(!opStack.empty() && opStack.top() == '(')
                opStack.pop();
            cout << opStack.stackStr() << "\t\t" << postfix << endl;
        }
        else if (isOperator(c)) {
            while (!opStack.empty() && precedence(opStack.top()) >= precedence(c) && opStack.top() != '(') {
                postfix += opStack.pop();
            }
            opStack.push(c);
            cout << opStack.stackStr() << "\t\t" << postfix << endl;
        }
    }

    while (!opStack.empty()) {
        postfix += opStack.pop();
        cout << step++ << "\t-\t" << opStack.stackStr() << "\t\t" << postfix << endl;
    }

    cout << "\nFinal Postfix Expression: " << postfix << endl;
}

int main() {
    string expr;
    cout << "Enter infix expression (no spaces, use single-letter variables): ";
    cin >> expr; // e.g., a-b*c-d/e+f

    infixToPostfix(expr);

    return 0;
}
