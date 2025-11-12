#include <iostream>
#include <fstream>
#include <cctype>
#include <string>
using namespace std;

int main() {
    string filename;
    char ch;
    int lines = 0, words = 0, characters = 0;
    bool inWord = false;

    cout << "Enter the filename: ";
    cin >> filename;

    ifstream file(filename);
    if (!file) {
        cerr << "Error: Could not open file " << filename << endl;
        return 1;
    }

    while (file.get(ch)) {
        characters++;

        if (ch == '\n')
            lines++;

        if (isspace(static_cast<unsigned char>(ch))) {
            inWord = false;
        } else if (!inWord) {
            inWord = true;
            words++;
        }
    }

    file.close();

    // Handle last line if file doesn’t end with newline
    if (characters > 0 && ch != '\n')
        lines++;

    cout << "\n----- Lexical Analysis Result -----\n";
    cout << "Total Characters: " << characters << endl;
    cout << "Total Words: " << words << endl;
    cout << "Total Lines: " << lines << endl;

    return 0;
}
