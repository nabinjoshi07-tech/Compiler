#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <string>
using namespace std;

int main() {
    unordered_map<string, string> macros; // Store macro name -> value
    string line;

    cout << "Enter the input file name (e.g. input.txt): ";
    string filename;
    cin >> filename;

    ifstream fin(filename);
    if (!fin) {
        cerr << "Error: Cannot open file " << filename << endl;
        return 1;
    }

    cout << "\n----- Expanded Output -----\n";

    while (getline(fin, line)) {
        stringstream ss(line);
        string word;

        // Check for macro definition
        ss >> word;
        if (word == "#define") {
            string macroName, macroValue;
            ss >> macroName;
            getline(ss, macroValue);
            // Trim leading spaces from macroValue
            if (!macroValue.empty() && macroValue[0] == ' ')
                macroValue = macroValue.substr(1);
            macros[macroName] = macroValue;
        } else {
            // Macro expansion
            for (auto &macro : macros) {
                size_t pos = 0;
                while ((pos = line.find(macro.first, pos)) != string::npos) {
                    line.replace(pos, macro.first.length(), macro.second);
                    pos += macro.second.length();
                }
            }
            cout << line << endl;
        }
    }

    fin.close();
    return 0;
}
