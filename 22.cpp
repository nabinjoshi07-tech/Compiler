#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Structure for TAC (Three-Address Code)
struct TAC {
    string result;
    string op;
    string arg1;
    string arg2;
};

// Generate assembly code for simple TAC
void generateAssembly(const vector<TAC> &code) {
    cout << "\n--- Generated Assembly Code ---\n";

    for (auto &stmt : code) {
        if (stmt.op == "=" && stmt.arg2.empty()) {
            // Assignment: result = arg1
            cout << "MOV " << stmt.result << ", " << stmt.arg1 << endl;
        } else if (stmt.op == "+") {
            cout << "MOV R0, " << stmt.arg1 << endl;
            cout << "ADD R0, " << stmt.arg2 << endl;
            cout << "MOV " << stmt.result << ", R0" << endl;
        } else if (stmt.op == "-") {
            cout << "MOV R0, " << stmt.arg1 << endl;
            cout << "SUB R0, " << stmt.arg2 << endl;
            cout << "MOV " << stmt.result << ", R0" << endl;
        } else if (stmt.op == "*") {
            cout << "MOV R0, " << stmt.arg1 << endl;
            cout << "MUL R0, " << stmt.arg2 << endl;
            cout << "MOV " << stmt.result << ", R0" << endl;
        } else if (stmt.op == "/") {
            cout << "MOV R0, " << stmt.arg1 << endl;
            cout << "DIV R0, " << stmt.arg2 << endl;
            cout << "MOV " << stmt.result << ", R0" << endl;
        } else {
            cout << "; Unknown operation: " << stmt.result << " = " << stmt.arg1 << " " << stmt.op << " " << stmt.arg2 << endl;
        }
    }
}

int main() {
    // Sample Three-Address Code
    vector<TAC> code = {
        {"t1", "+", "a", "b"},
        {"t2", "*", "t1", "c"},
        {"d", "=", "t2", ""}
    };

    cout << "--- Three-Address Code ---\n";
    for (auto &stmt : code) {
        if (stmt.op == "=" && stmt.arg2.empty())
            cout << stmt.result << " = " << stmt.arg1 << endl;
        else
            cout << stmt.result << " = " << stmt.arg1 << " " << stmt.op << " " << stmt.arg2 << endl;
    }

    generateAssembly(code);

    return 0;
}
