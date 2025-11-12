#include <iostream>
#include <string>
#include <cctype>
using namespace std;

string expr;
int indexExpr = 0;
int tempCount = 0;

// Function to get a new temporary variable
string newTemp() {
    return "t" + to_string(++tempCount);
}

// Forward declarations
string E(); // Expression
string T(); // Term
string F(); // Factor

// Helper function to get current character
char currentChar() {
    if (indexExpr < expr.length()) return expr[indexExpr];
    return '\0';
}

// Match expected character
void match(char expected) {
    if (currentChar() == expected) indexExpr++;
    else {
        cout << "Syntax Error: Expected '" << expected << "' at position " << indexExpr << endl;
        exit(1);
    }
}

// Factor -> (E) | id
string F() {
    if (currentChar() == '(') {
        match('(');
        string place = E();
        match(')');
        return place;
    } else if (isalnum(currentChar())) {
        string id;
        while (isalnum(currentChar())) {
            id += currentChar();
            indexExpr++;
        }
        return id;
    } else {
        cout << "Syntax Error at position " << indexExpr << endl;
        exit(1);
    }
}

// Term -> T * F | T / F | F
string T() {
    string place1 = F();
    while (currentChar() == '*' || currentChar() == '/') {
        char op = currentChar();
        match(op);
        string place2 = F();
        string temp = newTemp();
        cout << temp << " = " << place1 << " " << op << " " << place2 << endl;
        place1 = temp;
    }
    return place1;
}

// Expression -> E + T | E - T | T
string E() {
    string place1 = T();
    while (currentChar() == '+' || currentChar() == '-') {
        char op = currentChar();
        match(op);
        string place2 = T();
        string temp = newTemp();
        cout << temp << " = " << place1 << " " << op << " " << place2 << endl;
        place1 = temp;
    }
    return place1;
}

int main() {
    cout << "Enter arithmetic expression: ";
    getline(cin, expr);

    cout << "\n--- Syntax-Directed Translation (Three Address Code) ---\n";
    string result = E();

    if (indexExpr != expr.length()) {
        cout << "Syntax Error: Unexpected character at position " << indexExpr << endl;
    } else {
        cout << "\nFinal Result stored in: " << result << endl;
    }

    return 0;
}