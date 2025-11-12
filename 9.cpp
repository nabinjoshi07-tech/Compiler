#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

char newNT = 'Z';  // Used to generate new non-terminals

// Find the longest common prefix of two strings
string findLCP(const string& s1, const string& s2) {
    string lcp = "";
    int n = min(s1.length(), s2.length());
    for (int i = 0; i < n; ++i) {
        if (s1[i] == s2[i]) lcp += s1[i];
        else break;
    }
    return lcp;
}

// Print grammar in readable format
void printGrammar(const map<char, vector<string>>& grammar) {
    for (auto const& [nt, prods] : grammar) {
        cout << nt << " -> ";
        for (size_t i = 0; i < prods.size(); ++i) {
            cout << (prods[i].empty() ? "#" : prods[i])
                 << (i == prods.size() - 1 ? "" : " | ");
        }
        cout << endl;
    }
    cout << "-----------------------------" << endl;
}

// Eliminate immediate left recursion for all non-terminals
void eliminateLeftRecursion(map<char, vector<string>>& grammar) {
    map<char, vector<string>> newProds;

    for (auto &[nt, prods] : grammar) {
        vector<string> alphas, betas;

        for (const string& prod : prods) {
            if (!prod.empty() && prod[0] == nt) {
                alphas.push_back(prod.substr(1));  // remove left recursion
            } else {
                betas.push_back(prod);
            }
        }

        if (!alphas.empty()) {
            char ntPrime = newNT--;
            prods.clear();
            // beta productions
            for (const string& beta : betas) prods.push_back(beta + ntPrime);
            // alpha productions
            for (const string& alpha : alphas) newProds[ntPrime].push_back(alpha + ntPrime);
            newProds[ntPrime].push_back("#");  // epsilon
        }
    }

    for (auto &[nt, prods] : newProds) grammar[nt] = prods;
}

// Perform left factoring
void leftFactor(map<char, vector<string>>& grammar) {
    map<char, vector<string>> newGrammar;

    for (auto &[nt, prods] : grammar) {
        if (prods.size() <= 1) {
            newGrammar[nt] = prods;
            continue;
        }

        sort(prods.begin(), prods.end());

        for (int i = 0; i < prods.size(); ) {
            string lcp = prods[i];
            vector<string> group = {prods[i]};
            int j = i + 1;

            while (j < prods.size()) {
                string tempLCP = findLCP(lcp, prods[j]);
                if (tempLCP.empty()) break;
                lcp = tempLCP;
                group.push_back(prods[j]);
                j++;
            }

            if (group.size() > 1) {
                char ntPrime = newNT--;
                newGrammar[nt].push_back(lcp + ntPrime);
                for (const string& s : group) {
                    string remainder = s.substr(lcp.length());
                    newGrammar[ntPrime].push_back(remainder.empty() ? "#" : remainder);
                }
            } else {
                newGrammar[nt].push_back(prods[i]);
            }

            i = j;
        }
    }

    grammar = newGrammar;
}

// Main function
int main() {
    map<char, vector<string>> grammar;

    // Original grammar
    grammar['S'] = {"Aab", "Aac"};
    grammar['A'] = {"Ad", "Ae", "f"};

    cout << "Original Grammar:" << endl;
    printGrammar(grammar);

    // Add left recursion intentionally
    grammar['A'].push_back("Ag");
    cout << "After Adding Left Recursion (A -> Ag):" << endl;
    printGrammar(grammar);

    // Eliminate left recursion
    eliminateLeftRecursion(grammar);
    cout << "After Eliminating Left Recursion:" << endl;
    printGrammar(grammar);

    // First pass of left factoring
    leftFactor(grammar);
    cout << "After 1st Pass Left Factoring:" << endl;
    printGrammar(grammar);

    // Second pass to stabilize
    leftFactor(grammar);
    cout << "After 2nd Pass Left Factoring (Stabilized):" << endl;
    printGrammar(grammar);

    return 0;
}
