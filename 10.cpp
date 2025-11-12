#include <iostream>
#include <string>
#include <cctype>
#include <stdexcept>
#include <algorithm>

using namespace std;

string g_input;
size_t g_pos = 0;

// Forward declarations
int parse_expr();
int parse_term();
int parse_factor();

// Get current char without consuming
char peek() {
    return g_pos < g_input.length() ? g_input[g_pos] : '\0';
}

// Consume one char
void consume() {
    g_pos++;
}

// Parse a number
int parse_number() {
    int result = 0;
    while (g_pos < g_input.length() && isdigit(g_input[g_pos])) {
        result = result * 10 + (g_input[g_pos] - '0');
        consume();
    }
    return result;
}

// factor -> ( expr ) | number
int parse_factor() {
    if (peek() == '(') {
        consume(); // Consume '('
        int result = parse_expr();
        if (peek() != ')') {
            throw runtime_error("Mismatched parentheses");
        }
        consume(); // Consume ')'
        return result;
    } else {
        return parse_number();
    }
}

// term -> factor ( ('*' | '/') factor )*
int parse_term() {
    int result = parse_factor();
    while (peek() == '*' || peek() == '/') {
        char op = peek();
        consume();
        int right = parse_factor();
        if (op == '*') {
            result *= right;
        } else {
            if (right == 0) throw runtime_error("Division by zero");
            result /= right;
        }
    }
    return result;
}

// expr -> term ( ('+' | '-') term )*
int parse_expr() {
    int result = parse_term();
    while (peek() == '+' || peek() == '-') {
        char op = peek();
        consume();
        int right = parse_term();
        if (op == '+') {
            result += right;
        } else {
            result -= right;
        }
    }
    return result;
}

int main() {
    cout << "Enter expression: ";
    getline(cin, g_input);
    
    // Remove all whitespace
    g_input.erase(remove(g_input.begin(), g_input.end(), ' '), g_input.end());

    if (g_input.empty()) return 0;

    try {
        int result = parse_expr();
        // Check if we parsed the whole string
        if (g_pos == g_input.length()) {
            cout << "Result: " << result << endl;
        } else {
            cout << "Error: Unexpected characters at end." << endl;
        }
    } catch (const exception& e) {
        cerr << "Parse Error: " << e.what() << " at position " << g_pos << endl;
    }

    return 0;
}