#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Structure for a Statement
struct Statement {
    int id;
    string code;
};

// Structure for a Basic Block
struct BasicBlock {
    int id;
    vector<Statement> stmts;
    vector<int> successors; // IDs of successor blocks
};

// Check if statement is a leader (start of a basic block)
bool isLeader(const Statement &stmt, const vector<Statement> &stmts, int index) {
    // First statement is always a leader
    if (index == 0) return true;
    
    // If previous statement is a conditional or unconditional jump
    string prev = stmts[index - 1].code;
    if (prev.substr(0, 2) == "if" || prev.substr(0, 4) == "goto") return true;
    
    // If this statement is a target of a jump (label)
    if (stmt.code.back() == ':') return true;
    
    return false;
}

// Generate basic blocks
vector<BasicBlock> generateBasicBlocks(const vector<Statement> &stmts) {
    vector<BasicBlock> blocks;
    int blockID = 1;
    BasicBlock current;
    
    for (int i = 0; i < stmts.size(); i++) {
        if (isLeader(stmts[i], stmts, i)) {
            if (!current.stmts.empty()) {
                current.id = blockID++;
                blocks.push_back(current);
                current.stmts.clear();
            }
        }
        current.stmts.push_back(stmts[i]);
    }
    
    if (!current.stmts.empty()) {
        current.id = blockID++;
        blocks.push_back(current);
    }
    
    // Construct flow graph (successors)
    for (int i = 0; i < blocks.size(); i++) {
        string last = blocks[i].stmts.back().code;
        if (last.substr(0, 2) == "if") {
            // Conditional jump: two successors (next block + jump target)
            if (i + 1 < blocks.size()) blocks[i].successors.push_back(blocks[i+1].id);
            // Extract target label (after if ... goto label)
            size_t pos = last.find("goto");
            if (pos != string::npos) {
                string targetLabel = last.substr(pos + 5);
                for (auto &b : blocks) {
                    if (b.stmts[0].code == targetLabel + ":") {
                        blocks[i].successors.push_back(b.id);
                        break;
                    }
                }
            }
        } else if (last.substr(0, 4) == "goto") {
            // Unconditional jump: only jump target is successor
            string targetLabel = last.substr(5);
            for (auto &b : blocks) {
                if (b.stmts[0].code == targetLabel + ":") {
                    blocks[i].successors.push_back(b.id);
                    break;
                }
            }
        } else {
            // Normal statement: next block is successor
            if (i + 1 < blocks.size()) blocks[i].successors.push_back(blocks[i+1].id);
        }
    }
    
    return blocks;
}

// Display basic blocks and flow graph
void displayBlocks(const vector<BasicBlock> &blocks) {
    cout << "\n--- Basic Blocks ---\n";
    for (auto &b : blocks) {
        cout << "Block B" << b.id << ":\n";
        for (auto &s : b.stmts) {
            cout << "  " << s.code << endl;
        }
        cout << "  Successors: ";
        for (auto s : b.successors) cout << "B" << s << " ";
        cout << "\n\n";
    }
}

int main() {
    // Sample statements
    vector<Statement> stmts = {
        {1, "a = 0"},
        {2, "b = 10"},
        {3, "L1:"},
        {4, "if a >= b goto L2"},
        {5, "a = a + 1"},
        {6, "goto L1"},
        {7, "L2:"},
        {8, "c = a + b"}
    };

    vector<BasicBlock> blocks = generateBasicBlocks(stmts);
    displayBlocks(blocks);

    return 0;
}
