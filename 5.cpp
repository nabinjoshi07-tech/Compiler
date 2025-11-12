#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include <set>
using namespace std;

// Set of keywords
set<string> keywords = {
    "int", "float", "if", "else", "while", "for", "return", "char", "double", "void", "break", "continue"
};

// Function to check if a string is a keyword
bool isKeyword(const string &str) {
    return keywords.find(str) != keywords.end();
}

// Function to check if a string is a valid identifier (using FA)
bool isIdentifier(const string &str) {
    // FA for identifier:
    // q0: Start → if letter/_ → q1
    // q1: letter/digit/_ → stay in q1
    if (!isalpha(str[0]) && str[0] != '_')
        return false;

    for (int i = 1; i < str.size(); i++) {
        if (!isalnum(str[i]) && str[i] != '_')
            return false;
    }
    return true;
}

// Function to check if a string is a valid number (using FA)
bool isNumber(const string &str) {
    // FA for number:
    // q0 → digits → q1 → (optional . → digits → q2)
    int i = 0, state = 0;
    bool hasDecimal = false;

    while (i < str.size()) {
        char c = str[i];
        if (isdigit(c)) {
            state = 1;
        } else if (c == '.' && !hasDecimal) {
            hasDecimal = true;
            state = 2;
        } else {
            return false;
        }
        i++;
    }
    return (state == 1 || state == 2);
}

// Function to check if a character is an operator (using FA)
bool isOperator(char c) {
    string ops = "+-*/%=<>&|!";
    return ops.find(c) != string::npos;
}

// Function to tokenize input and classify tokens
void lexicalAnalyzer(const string &input) {
    cout << "\n===== Lexical Analysis =====\n";
    string token = "";

    for (int i = 0; i < input.size(); i++) {
        char c = input[i];

        // Skip spaces
        if (isspace(c)) {
            if (!token.empty()) {
                // Process previous token
                if (isKeyword(token))
                    cout << token << " → Keyword\n";
                else if (isIdentifier(token))
                    cout << token << " → Identifier\n";
                else if (isNumber(token))
                    cout << token << " → Number\n";
                else
                    cout << token << " → Unknown Token ❌\n";
                token.clear();
            }
            continue;
        }

        // Operator detection
        if (isOperator(c)) {
            if (!token.empty()) {
                if (isKeyword(token))
                    cout << token << " → Keyword\n";
                else if (isIdentifier(token))
                    cout << token << " → Identifier\n";
                else if (isNumber(token))
                    cout << token << " → Number\n";
                else
                    cout << token << " → Unknown Token ❌\n";
                token.clear();
            }
            cout << c << " → Operator\n";
        }

        // Accumulate identifiers/numbers
        else {
            token += c;
        }
    }

    // Process last token
    if (!token.empty()) {
        if (isKeyword(token))
            cout << token << " → Keyword\n";
        else if (isIdentifier(token))
            cout << token << " → Identifier\n";
        else if (isNumber(token))
            cout << token << " → Number\n";
        else
            cout << token << " → Unknown Token ❌\n";
    }
}

int main() {
    string input;
    cout << "Enter a line of code: ";
    getline(cin, input);

    lexicalAnalyzer(input);
    return 0;
}
