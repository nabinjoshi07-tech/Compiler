#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Function to check if a character is a valid operator
bool isOperator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/');
}

// Function to check if a string is a valid identifier
bool isIdentifier(const string& str) {
    if (!isalpha(str[0]) && str[0] != '_')
        return false;
    for (char c : str) {
        if (!isalnum(c) && c != '_')
            return false;
    }
    return true;
}

// Function to check if a string is a valid number
bool isNumber(const string& str) {
    for (char c : str) {
        if (!isdigit(c))
            return false;
    }
    return true;
}

// Function to perform lexical and syntax analysis
void analyzeExpression(const string& expr) {
    cout << "\nAnalyzing Expression: " << expr << endl;

    int i = 0;
    string token;
    bool expectOperand = true; // Helps detect syntax errors

    while (i < expr.size()) {
        char ch = expr[i];

        // Skip spaces
        if (isspace(ch)) {
            i++;
            continue;
        }

        // Identifier or number token
        if (isalpha(ch) || isdigit(ch) || ch == '_') {
            token.clear();
            while (i < expr.size() && (isalnum(expr[i]) || expr[i] == '_'))
                token += expr[i++];

            // Lexical validation
            if (isdigit(token[0])) {
                if (!isNumber(token)) {
                    cout << "Lexical Error: Invalid number \"" << token << "\"\n";
                    return;
                }
            } else if (!isIdentifier(token)) {
                cout << "Lexical Error: Invalid identifier \"" << token << "\"\n";
                return;
            }

            // Syntax expectation check
            if (!expectOperand) {
                cout << "Syntax Error: Unexpected operand \"" << token << "\"\n";
                return;
            }

            expectOperand = false; // Next should be operator or semicolon
        }

        // Operator token
        else if (isOperator(ch)) {
            if (expectOperand) {
                cout << "Syntax Error: Operator '" << ch << "' found without left operand.\n";
                return;
            }
            expectOperand = true;
            i++;
        }

        // Assignment or semicolon
        else if (ch == '=' || ch == ';') {
            // '=' can only appear once and only after an identifier
            if (ch == '=' && i == 0) {
                cout << "Syntax Error: Expression cannot start with '='\n";
                return;
            }
            i++;
        }

        // Invalid character
        else {
            cout << "Lexical Error: Invalid character '" << ch << "' found.\n";
            return;
        }
    }

    // Final syntax check
    if (expectOperand)
        cout << "Syntax Error: Expression ends unexpectedly after operator.\n";
    else
        cout << "No Lexical or Syntax Errors Found ✅\n";
}

int main() {
    string expr;
    cout << "Enter an arithmetic expression: ";
    getline(cin, expr);

    analyzeExpression(expr);
    return 0;
}
