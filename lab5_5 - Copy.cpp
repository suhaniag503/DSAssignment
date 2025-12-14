#include <iostream>
#include <string>
using namespace std;

class IntStack {
    int data[1000];
    int topIdx;
public:
    IntStack() : topIdx(-1) {}
    bool push(int x) {
        if (topIdx == 999) return false;
        data[++topIdx] = x;
        return true;
    }
    bool pop(int &v) {
        if (topIdx == -1) return false;
        v = data[topIdx--];
        return true;
    }
    bool isEmpty() const { return topIdx == -1; }
    bool isSingle() const { return topIdx == 0; }
};

bool evaluatePostfix(const string& exp, int &result) {
    IntStack s;
    for (char c : exp) {
        if (isdigit(c)) {
            s.push(c - '0');
        } else if (c == '+' || c == '-' || c == '*' || c == '/') {
            int val2, val1;
            if (!s.pop(val2) || !s.pop(val1)) {
                cout << "Error: Not enough operands for operator " << c << endl;
                return false;
            }
            int res = 0;
            switch (c) {
                case '+': res = val1 + val2; break;
                case '-': res = val1 - val2; break;
                case '*': res = val1 * val2; break;
                case '/':
                    if (val2 == 0) {
                        cout << "Error: Division by zero." << endl;
                        return false;
                    }
                    res = val1 / val2; break;
            }
            s.push(res);
        } else {
            cout << "Error: Invalid character '" << c << "' in input.\n";
            return false;
        }
    }
    if (!s.pop(result) || !s.isEmpty()) {
        cout << "Error: Malformed postfix expression.\n";
        return false;
    }
    return true;
}

int main() {
    string expr;
    cout << "Enter postfix expression (e.g. 23*54*+9-): ";
    cin >> expr;
    int result;
    if (evaluatePostfix(expr, result)) {
        cout << "Result: " << result << endl;
    }
    return 0;
}
