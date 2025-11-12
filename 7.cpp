#include <bits/stdc++.h>
using namespace std;

// Function to check if input is an identifier
bool isIdentifier(const string &s) {
    if (!(isalpha(s[0]) || s[0] == '_')) return false;
    for (int i = 1; i < s.size(); ++i)
        if (!(isalnum(s[i]) || s[i] == '_')) return false;
    return true;
}

// Function to check if input is a number (integer)
bool isNumber(const string &s) {
    if (s.empty()) return false;
    for (char c : s)
        if (!isdigit(c)) return false;
    return true;
}

// Function to simulate DFA for recognizing tokens
void simulateDFA(const string &token) {
    if (isIdentifier(token))
        cout << token << " → Identifier\n";
    else if (isNumber(token))
        cout << token << " → Number\n";
    else
        cout << token << " → Invalid Token\n";
}

int main() {
    cout << "DFA Simulation for Token Recognition\n";
    cout << "------------------------------------\n";
    cout << "Enter tokens separated by spaces:\n> ";

    string token;
    while (cin >> token) simulateDFA(token);
    return 0;
}
