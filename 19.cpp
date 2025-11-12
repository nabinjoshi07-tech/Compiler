#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Structure to store a quadruple
struct Quadruple {
    string op;
    string arg1;
    string arg2;
    string result;
};

// Global list of quadruples
vector<Quadruple> quadList;
int nextInstr = 0; // next instruction number

// Utility functions for backpatching
void backpatch(const vector<int> &list, int target) {
    for (int i : list) {
        quadList[i].result = to_string(target);
    }
}

// Merge two lists
vector<int> merge(const vector<int> &list1, const vector<int> &list2) {
    vector<int> result = list1;
    result.insert(result.end(), list2.begin(), list2.end());
    return result;
}

// Generate a new quadruple
int genQuad(string op, string arg1, string arg2, string result="") {
    quadList.push_back({op, arg1, arg2, result});
    return nextInstr++;
}

// Boolean expression representation
struct BoolExpr {
    vector<int> trueList;
    vector<int> falseList;
};

// Relational expression -> generates true and false lists
BoolExpr relExpr(string a, string op, string b) {
    BoolExpr bexpr;
    int tInstr = genQuad("if" + op, a, b, "");  // jump if true (to be backpatched)
    bexpr.trueList.push_back(tInstr);
    int fInstr = genQuad("goto", "", "", "");    // jump if false (to be backpatched)
    bexpr.falseList.push_back(fInstr);
    return bexpr;
}

// Example: if-else statement backpatching
void exampleIfElse() {
    cout << "\n--- Example: if (a < b) then c = 1 else c = 2 ---\n";

    BoolExpr cond = relExpr("a", "<", "b");

    // True branch
    backpatch(cond.trueList, nextInstr);
    genQuad("=", "1", "", "c");

    // False branch
    int gotoEnd = genQuad("goto", "", "", "");  // jump to end
    backpatch(cond.falseList, nextInstr);
    genQuad("=", "2", "", "c");

    // Backpatch end
    vector<int> endList = {gotoEnd};
    backpatch(endList, nextInstr);
}

// Example: while loop backpatching
void exampleWhile() {
    cout << "\n--- Example: while (a != b) do a = a + 1 ---\n";
    int beginLoop = nextInstr;

    BoolExpr cond = relExpr("a", "!=", "b");

    // True branch (loop body)
    backpatch(cond.trueList, nextInstr);
    genQuad("+", "a", "1", "a");

    // Jump back to condition
    int gotoCond = genQuad("goto", "", "", ""); // placeholder
    quadList[gotoCond].result = to_string(beginLoop); // patch jump to beginning

    // False branch (exit)
    backpatch(cond.falseList, nextInstr);
}

// Display quadruples
void displayQuads() {
    cout << "\n--- Quadruples ---\n";
    cout << "No\tOp\tArg1\tArg2\tResult\n";
    for (int i = 0; i < quadList.size(); i++) {
        cout << i << "\t" << quadList[i].op << "\t" 
             << quadList[i].arg1 << "\t" << quadList[i].arg2 << "\t" 
             << quadList[i].result << endl;
    }
}

int main() {
    exampleIfElse();
    exampleWhile();
    displayQuads();
    return 0;
}
