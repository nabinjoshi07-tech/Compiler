#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Function to determine type based on variable name or literal
string getType(string token) {
    if (isdigit(token[0])) {
        if (token.find('.') != string::npos)
            return "float";
        else
            return "int";
    }
    else if (isalpha(token[0])) {
        // Assume variable naming convention: i_ = int, f_ = float, c_ = char
        if (token[0] == 'i') return "int";
        if (token[0] == 'f') return "float";
        if (token[0] == 'c') return "char";
    }
    return "unknown";
}

// Function to perform type checking and conversion
string typeCheck(string t1, string t2, char op) {
    if (t1 == "unknown" || t2 == "unknown") return "Error: Unknown type";

    // Type conversion rules
    if (t1 == t2) return t1;
    if ((t1 == "float" && t2 == "int") || (t1 == "int" && t2 == "float"))
        return "float";  // implicit conversion to float
    if ((t1 == "char" && t2 == "int") || (t1 == "int" && t2 == "char"))
        return "int";    // char promoted to int
    if ((t1 == "char" && t2 == "float") || (t1 == "float" && t2 == "char"))
        return "float";  // char promoted to float

    return "Error: Incompatible types";
}

int main() {
    string op1, op2;
    char oper;

    cout << "Enter first operand: ";
    cin >> op1;
    cout << "Enter operator (+, -, *, /): ";
    cin >> oper;
    cout << "Enter second operand: ";
    cin >> op2;

    string type1 = getType(op1);
    string type2 = getType(op2);

    cout << "\nOperand 1 Type: " << type1;
    cout << "\nOperand 2 Type: " << type2;

    string resultType = typeCheck(type1, type2, oper);

    cout << "\n\nResult Type after checking/conversion: " << resultType << endl;

    return 0;
}
