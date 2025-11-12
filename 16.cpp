#include <iostream>
#include <stack>
#include <string>
#include <cctype>
using namespace std;

// Function to generate a new temporary variable
int tempCount = 0;
string newTemp() {
    return "t" + to_string(++tempCount);
}

// Function to check if a character is an operator
bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

// Function to get operator precedence
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// Function to convert infix to Three Address Code
void generateTAC(string expr) {
    stack<string> operands;   // for operands and temporary variables
    stack<char> operators;    // for operators

    for (int i = 0; i < expr.length(); i++) {
        char c = expr[i];

        if (isspace(c)) continue;

        if (isalnum(c)) {
            // Handle multi-character operands (like a, b, x1)
            string operand;
            while (i < expr.length() && (isalnum(expr[i]) || expr[i]=='_')) {
                operand += expr[i];
                i++;
            }
            i--;  // adjust for loop increment
            operands.push(operand);
        }
        else if (c == '(') {
            operators.push(c);
        }
        else if (c == ')') {
            while (!operators.empty() && operators.top() != '(') {
                string op2 = operands.top(); operands.pop();
                string op1 = operands.top(); operands.pop();
                char op = operators.top(); operators.pop();
                string temp = newTemp();
                cout << temp << " = " << op1 << " " << op << " " << op2 << endl;
                operands.push(temp);
            }
            if (!operators.empty()) operators.pop(); // pop '('
        }
        else if (isOperator(c)) {
            while (!operators.empty() && precedence(operators.top()) >= precedence(c)) {
                string op2 = operands.top(); operands.pop();
                string op1 = operands.top(); operands.pop();
                char op = operators.top(); operators.pop();
                string temp = newTemp();
                cout << temp << " = " << op1 << " " << op << " " << op2 << endl;
                operands.push(temp);
            }
            operators.push(c);
        }
    }

    // Process remaining operators
    while (!operators.empty()) {
        string op2 = operands.top(); operands.pop();
        string op1 = operands.top(); operands.pop();
        char op = operators.top(); operators.pop();
        string temp = newTemp();
        cout << temp << " = " << op1 << " " << op << " " << op2 << endl;
        operands.push(temp);
    }

    cout << "\nFinal Result stored in: " << operands.top() << endl;
}

int main() {
    string expression;
    cout << "Enter an arithmetic expression: ";
    getline(cin, expression);

    cout << "\n--- Generated Three Address Code ---\n";
    generateTAC(expression);

    return 0;
}
