#include <iostream>
#include <vector>
#include <stack>
#include <map>
using namespace std;

struct State {
    map<char, vector<int>> trans; // transitions
};

struct NFA {
    vector<State> states;
    int start, end;
    
    NFA() { start = end = -1; }
    NFA(int s, int e) : start(s), end(e) {}
    
    void addState() { states.push_back(State()); }
    void addTrans(int from, char symbol, int to) {
        states[from].trans[symbol].push_back(to);
    }
};

class RegexToNFA {
private:
    NFA nfa;
    int stateCount = 0;
    
    int newState() {
        nfa.addState();
        return stateCount++;
    }
    
    // Basic NFA for single character
    NFA basic(char c) {
        int s = newState(), e = newState();
        nfa.addTrans(s, c, e);
        return NFA(s, e);
    }
    
    // Concatenation: nfa1.nfa2
    NFA concat(NFA n1, NFA n2) {
        nfa.addTrans(n1.end, '#', n2.start); // epsilon transition
        return NFA(n1.start, n2.end);
    }
    
    // Union: nfa1|nfa2
    NFA unionOp(NFA n1, NFA n2) {
        int s = newState(), e = newState();
        nfa.addTrans(s, '#', n1.start);
        nfa.addTrans(s, '#', n2.start);
        nfa.addTrans(n1.end, '#', e);
        nfa.addTrans(n2.end, '#', e);
        return NFA(s, e);
    }
    
    // Kleene star: nfa*
    NFA star(NFA n) {
        int s = newState(), e = newState();
        nfa.addTrans(s, '#', n.start);
        nfa.addTrans(s, '#', e);
        nfa.addTrans(n.end, '#', n.start);
        nfa.addTrans(n.end, '#', e);
        return NFA(s, e);
    }
    
public:
    NFA convert(string regex) {
        stack<NFA> nfaStack;
        
        for (char c : regex) {
            if (c == '|') {
                NFA n2 = nfaStack.top(); nfaStack.pop();
                NFA n1 = nfaStack.top(); nfaStack.pop();
                nfaStack.push(unionOp(n1, n2));
            }
            else if (c == '.') { // concatenation operator
                NFA n2 = nfaStack.top(); nfaStack.pop();
                NFA n1 = nfaStack.top(); nfaStack.pop();
                nfaStack.push(concat(n1, n2));
            }
            else if (c == '*') {
                NFA n = nfaStack.top(); nfaStack.pop();
                nfaStack.push(star(n));
            }
            else { // operand
                nfaStack.push(basic(c));
            }
        }
        
        nfa.start = nfaStack.top().start;
        nfa.end = nfaStack.top().end;
        return nfa;
    }
    
    void printNFA() {
        cout << "\nNFA States: " << nfa.states.size() << "\n";
        cout << "Start: " << nfa.start << ", End: " << nfa.end << "\n\n";
        cout << "Transitions:\n";
        for (int i = 0; i < nfa.states.size(); i++) {
            for (auto& [symbol, destinations] : nfa.states[i].trans) {
                for (int dest : destinations) {
                    cout << "State " << i << " --" << (symbol == '#' ? "ε" : string(1, symbol)) 
                         << "--> State " << dest << "\n";
                }
            }
        }
    }
};

int main() {
    // Input regex in postfix notation
    // Example: "ab." = ab (concat), "ab|" = a|b (union), "a*" = a* (star)
    string regex = "ab.c|*"; // (ab|c)*
    
    cout << "Regular Expression (postfix): " << regex << "\n";
    
    RegexToNFA converter;
    converter.convert(regex);
    converter.printNFA();
    
    cout << "\nExamples:\n";
    cout << "ab.   = ab (concatenation)\n";
    cout << "ab|   = a|b (union)\n";
    cout << "a*    = a* (kleene star)\n";
    cout << "ab.c. = abc (multiple concat)\n";
    cout << "ab|*  = (a|b)* (union then star)\n";
    
    return 0;
}