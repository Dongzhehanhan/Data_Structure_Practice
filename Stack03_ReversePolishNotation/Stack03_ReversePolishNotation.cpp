#include <cctype>
#include <iostream>
#include <stack>
using namespace std;

int calculatePostfix(const string& postfix) {
    stack<int> s;
    for (char c : postfix) {
        if (isdigit(c)) {
            s.push(c - '0');
        }
        else {
            int rightOp = s.top();
            s.pop();
            int leftOp = s.top();
            s.pop();
            switch (c) {
            case '+':
                s.push(leftOp + rightOp);
                break;
            case '-':
                s.push(leftOp - rightOp);
                break;
            case '*':
                s.push(leftOp * rightOp);
                break;
            case '/':
                s.push(leftOp / rightOp);
                break;
            default:
                cout << "Wrong operator!";
                return -1;
            }
        }
    }
    return s.top();
}
int main() {
    string s;
    cout << "Please input notation:";

    cin >> s;
    int m = calculatePostfix(s);

    cout << m << endl;
}
