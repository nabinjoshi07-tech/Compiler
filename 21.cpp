#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <map>
using namespace std;

// Structure for a three-address code statement
struct TAC {
    string result;
    string op;
    string arg1;
    string arg2;
};

// Function to check if a string is a number
bool isNumber(const string &s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit((unsigned char)c)) // safer type cast
            return false;
    }
    return true;
}

// Constant Folding: evaluate expressions with constant operands
void constantFolding(vector<TAC> &code) {
    for (auto &stmt : code) {
        if (isNumber(stmt.arg1) && isNumber(stmt.arg2)) {
            int a = stoi(stmt.arg1);
            int b = stoi(stmt.arg2);
            int res = 0;
            bool valid = true;

            if (stmt.op == "+") res = a + b;
            else if (stmt.op == "-") res = a - b;
            else if (stmt.op == "*") res = a * b;
            else if (stmt.op == "/") {
                if (b != 0) res = a / b;
                else {
                    cout << "Warning: Division by zero in statement " << stmt.result << endl;
                    valid = false;
                }
            } else valid = false;

            if (valid) {
                cout << "Constant folding: " << stmt.arg1 << " " << stmt.op << " " << stmt.arg2
                     << " → " << res << endl;
                stmt.op = "=";
                stmt.arg1 = to_string(res);
                stmt.arg2 = "";
            }
        }
    }
}

// Dead Code Elimination: remove assignments to variables that are never used
void deadCodeElimination(vector<TAC> &code) {
    map<string, bool> used;

    // Mark all used variables (appear as arg1 or arg2)
    for (auto &stmt : code) {
        if (!stmt.arg1.empty() && !isNumber(stmt.arg1)) used[stmt.arg1] = true;
        if (!stmt.arg2.empty() && !isNumber(stmt.arg2)) used[stmt.arg2] = true;
    }

    vector<TAC> optimized;
    for (auto &stmt : code) {
        if (stmt.op == "=" || stmt.op == "+" || stmt.op == "-" || stmt.op == "*" || stmt.op == "/") {
            if (used.find(stmt.result) != used.end() || stmt.result.empty()) {
                optimized.push_back(stmt);
            } else {
                cout << "Eliminating dead code: " << stmt.result << " = "
                     << stmt.arg1 << " " << stmt.op << " " << stmt.arg2 << endl;
            }
        } else {
            optimized.push_back(stmt); // keep other statements
        }
    }
    code = optimized;
}

// Display TAC
void displayTAC(const vector<TAC> &code) {
    cout << "\n--- Three Address Code ---\n";
    for (auto &stmt : code) {
        if (stmt.op == "=" && stmt.arg2.empty())
            cout << stmt.result << " = " << stmt.arg1 << endl;
        else
            cout << stmt.result << " = " << stmt.arg1 << " " << stmt.op << " " << stmt.arg2 << endl;
    }
}

int main() {
    // Sample three-address code
    vector<TAC> code = {
        {"t1", "+", "2", "3"},        // constant folding
        {"t2", "*", "t1", "4"},       // uses previous temp
        {"a", "=", "t2", ""},         
        {"b", "=", "5", ""},          // dead code if b is never used
        {"c", "+", "a", "2"}          // c depends on a
    };

    cout << "--- Original Code ---\n";
    displayTAC(code);

    // Perform optimizations
    constantFolding(code);
    deadCodeElimination(code);

    cout << "\n--- Optimized Code ---\n";
    displayTAC(code);

    return 0;
}