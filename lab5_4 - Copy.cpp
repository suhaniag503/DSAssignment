#include <iostream>
#include <string>
using namespace std;

// Simple stack using array for characters
class CharStack {
    char data[1000];
    int topIdx;
public:
    CharStack() : topIdx(-1) {}
    bool push(char c) {
        if (topIdx == 999) return false; // overflow
        data[++topIdx] = c;
        return true;
    }
    char pop() {
        if (topIdx == -1) return '\0'; // underflow
        return data[topIdx--];
    }
    char top() const {
        if (topIdx == -1) return '\0';
        return data[topIdx];
    }
    bool empty() const { return topIdx == -1; }
};

bool isMatching(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

bool isBalanced(const string& str) {
    CharStack s;
    for (char c : str) {
        if (c == '(' || c == '{' || c == '[')
            s.push(c);
        else if (c == ')' || c == '}' || c == ']') {
            char open = s.pop();
            if (!isMatching(open, c))
                return false;
        }
    }
    return s.empty();
}

int main() {
    string expr;
    cout << "Enter string containing only (), {}, []: ";
    cin >> expr;

    if (isBalanced(expr))
        cout << "The string is balanced.\n";
    else
        cout << "The string is NOT balanced.\n";
    return 0;
}
