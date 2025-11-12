#include <bits/stdc++.h>
using namespace std;

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '=';
}

bool isDelimiter(char c) {
    return isspace(c) || c == '(' || c == ')' || c == ';';
}

bool isIdentifier(const string &s) {
    if (!isalpha(s[0]) && s[0] != '_') return false;
    for (char c : s)
        if (!isalnum(c) && c != '_') return false;
    return true;
}

bool isNumber(const string &s) {
    return !s.empty() && all_of(s.begin(), s.end(), ::isdigit);
}

int main() {
    string expr;
    cout << "Enter an arithmetic expression:\n> ";
    getline(cin, expr);

    cout << "\nTokens:\n---------------------------------\n";

    string token;
    for (int i = 0; i < expr.size(); ++i) {
        char c = expr[i];

        if (isDelimiter(c) || isOperator(c)) {
            if (!token.empty()) {
                if (isIdentifier(token))
                    cout << token << "  --> Identifier\n";
                else if (isNumber(token))
                    cout << token << "  --> Number\n";
                else
                    cout << token << "  --> Invalid Token\n";
                token.clear();
            }

            if (isOperator(c))
                cout << c << "  --> Operator\n";
            else if (c == '(' || c == ')')
                cout << c << "  --> Parenthesis\n";
            else if (c == ';')
                cout << c << "  --> End of Statement\n";
        }
        else {
            token += c;
        }
    }

    if (!token.empty()) {
        if (isIdentifier(token))
            cout << token << "  --> Identifier\n";
        else if (isNumber(token))
            cout << token << "  --> Number\n";
        else
            cout << token << "  --> Invalid Token\n";
    }

    return 0;
}
