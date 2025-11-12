#include <iostream>
#include <string>
#include <cctype>
#include <cstdio>

using namespace std;

int tempCount = 1;

// Function to generate temporary variable name (T1, T2, etc.)
string newTemp() {
    return "T" + to_string(tempCount++);
}

// Function to check if a character is an operator
bool isOperator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/');
}

// Function to generate code for two operands and an operator
void generateCode(char op1, char op, char op2, const string& result) {
    cout << result << " = " << op1 << " " << op << " " << op2 << endl;
}

// Simple one-pass translator
void onePassAssembler(const string& exp) {
    string temp;
    char lhs, op1, op2, op;
    int i = 0;

    // Skip initial spaces
    while (i < exp.size() && exp[i] == ' ')
        i++;

    // Expect assignment: A = B + C * D
    lhs = exp[i++]; // e.g. A

    // Skip spaces and '='
    while (i < exp.size() && (exp[i] == ' ' || exp[i] == '='))
        i++;

    // Process right-hand side
    op1 = exp[i++]; // first operand

    while (i < exp.size() && exp[i] != '\0' && exp[i] != '\n') {
        if (isOperator(exp[i])) {
            op = exp[i++];
            while (i < exp.size() && exp[i] == ' ')
                i++;
            op2 = exp[i++];

            temp = newTemp();
            generateCode(op1, op, op2, temp);

            // Use the first character of temp (e.g., 'T') for next operand
            op1 = temp[0];
        } else {
            i++;
        }
    }

    // Final assignment
    cout << lhs << " = " << temp << endl;
}

int main() {
    string expr;
    cout << "Enter an arithmetic expression (e.g. A = B + C * D): ";
    getline(cin, expr);

    cout << "\nGenerated Intermediate Code:\n";
    onePassAssembler(expr);

    return 0;
}
