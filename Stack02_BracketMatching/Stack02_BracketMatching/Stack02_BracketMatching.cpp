#include <iostream>
using namespace std;

const int maxsize = 1e4 + 10;
template <class T>
class Stack {
public:
    bool empty() { return top == -1; }
    bool full() { return top == maxsize - 1; }
    void push(T k) {//assert(!full());
        A[++top] = k;
    }
    T pop() {//assert(!empty());
        return A[top--];
    }
    T peek() {//assert(!empty());
        return A[top];
    }
private:
    T A[maxsize];
    int top = -1;
};

bool matchSmallBracket(string str)
{
    int n = str.size();
    Stack<char> bracket;
    for (int i = 0; i < n; i++)
    {
        if (str[i] == '(')
        {
            bracket.push(str[i]);
        }
        else if (str[i] == ')')
        {
            if (bracket.empty())
            {
                return false;
            }
            bracket.pop();
        }
    }
    return bracket.empty();
}

bool matchBrackets(string str)
{
    int n = str.size();
    Stack<char> bracket;
    char pair[150] = { 0 };
    pair['('] = ')';
    pair['['] = ']';
    pair['{'] = '}';
    for (int i = 0; i < n; i++)
    {
        if (str[i] == '(' || str[i] == '[' || str[i] == '{')
        {
            bracket.push(str[i]);
        }
        else if (str[i] == ')' || str[i] == ']' || str[i] == '}')
        {
            if (bracket.empty())
            {
                return false;
            }
            if (pair[bracket.pop()] != str[i])
            {
                return false;
            }
        }
    }
    return bracket.empty();
}

int main() {
    string s;
    cout << "Please input the string:";
    cin >> s;
    bool small = matchSmallBracket(s);
    bool all = matchBrackets(s);
    if (small)
        printf("Small brackets are matched!");
    else
        printf("Small brackets are unmatched!");
    if (all)
        printf("All of the brackets are matched!");
    else
    {
        if (small && !all)
        {
            printf("But ");
        }
        printf("Not all of the brackets are matched!");
    }

    return 0;
}
