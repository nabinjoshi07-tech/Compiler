#include <iostream>
#include <string>
#include <stack>
#include <stdexcept>
#include <cctype>

using namespace std;

// Function to get the precedence of an operator
int getPrecedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0; // For parentheses or other chars
}

// Function to apply an operation to the top two operands
void applyOp(stack<int>& operands, stack<char>& ops) {
    // Check if stacks are empty
    if (ops.empty() || operands.size() < 2) {
        throw runtime_error("Invalid expression");
    }

    char op = ops.top();
    ops.pop();

    int val2 = operands.top();
    operands.pop();
    int val1 = operands.top();
    operands.pop();

    if (op == '+') {
        operands.push(val1 + val2);
    } else if (op == '-') {
        operands.push(val1 - val2);
    } else if (op == '*') {
        operands.push(val1 * val2);
    } else if (op == '/') {
        if (val2 == 0) throw runtime_error("Division by zero");
        operands.push(val1 / val2);
    }
}

int main() {
    cout << "Enter expression: ";
    string line;
    getline(cin, line);

    stack<int> operands;
    stack<char> ops;

    try {
        for (int i = 0; i < line.length(); ++i) {
            char c = line[i];

            if (isspace(c)) {
                continue; // Skip whitespace
            } 
            // If it's a number (can be multi-digit)
            else if (isdigit(c)) {
                int val = 0;
                // Read the full number
                while (i < line.length() && isdigit(line[i])) {
                    val = (val * 10) + (line[i] - '0');
                    i++;
                }
                i--; // Decrement i as the for-loop will increment it
                operands.push(val);
            } 
            // Handle opening parenthesis
            else if (c == '(') {
                ops.push(c);
            } 
            // Handle closing parenthesis
            else if (c == ')') {
                // Apply all ops inside the parentheses
                while (!ops.empty() && ops.top() != '(') {
                    applyOp(operands, ops);
                }
                if (ops.empty()) throw runtime_error("Mismatched parentheses");
                ops.pop(); // Pop the '('
            } 
            // Handle operators
            else {
                // While top of stack has >= precedence, apply it
                while (!ops.empty() && getPrecedence(ops.top()) >= getPrecedence(c)) {
                    applyOp(operands, ops);
                }
                ops.push(c); // Push the current operator
            }
        }

        // Apply any remaining operations
        while (!ops.empty()) {
            if (ops.top() == '(') throw runtime_error("Mismatched parentheses");
            applyOp(operands, ops);
        }

        // The final result is the only item on the operand stack
        if (operands.size() != 1) throw runtime_error("Invalid expression");
        
        cout << "Result: " << operands.top() << endl;

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}