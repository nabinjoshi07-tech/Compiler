#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Symbol {
    string name;
    string dataType;
    string scope;
    int address;
};

class SymbolTable {
    vector<Symbol> table;

public:
    // Insert a new identifier
    void insertSymbol() {
        Symbol sym;
        cout << "Enter Identifier Name: ";
        cin >> sym.name;
        cout << "Enter Data Type (int/float/char/etc): ";
        cin >> sym.dataType;
        cout << "Enter Scope (local/global): ";
        cin >> sym.scope;
        cout << "Enter Memory Address: ";
        cin >> sym.address;

        // Check if already exists
        for (auto &s : table) {
            if (s.name == sym.name && s.scope == sym.scope) {
                cout << "Error: Identifier already exists in this scope!\n";
                return;
            }
        }

        table.push_back(sym);
        cout << "Identifier inserted successfully.\n";
    }

    // Modify an existing identifier
    void modifySymbol() {
        string name, scope;
        cout << "Enter Identifier Name to Modify: ";
        cin >> name;
        cout << "Enter Scope: ";
        cin >> scope;

        for (auto &s : table) {
            if (s.name == name && s.scope == scope) {
                cout << "Enter New Data Type: ";
                cin >> s.dataType;
                cout << "Enter New Memory Address: ";
                cin >> s.address;
                cout << "Identifier modified successfully.\n";
                return;
            }
        }
        cout << "Error: Identifier not found in the given scope!\n";
    }

    // Delete an identifier
    void deleteSymbol() {
        string name, scope;
        cout << "Enter Identifier Name to Delete: ";
        cin >> name;
        cout << "Enter Scope: ";
        cin >> scope;

        for (auto it = table.begin(); it != table.end(); ++it) {
            if (it->name == name && it->scope == scope) {
                table.erase(it);
                cout << "Identifier deleted successfully.\n";
                return;
            }
        }
        cout << "Error: Identifier not found in the given scope!\n";
    }

    // Display all identifiers in the symbol table
    void display() {
        if (table.empty()) {
            cout << "\nSymbol Table is empty.\n";
            return;
        }

        cout << "\n---------------- SYMBOL TABLE ----------------\n";
        cout << "Name\tDataType\tScope\t\tAddress\n";
        cout << "----------------------------------------------\n";
        for (auto &s : table) {
            cout << s.name << "\t" << s.dataType << "\t\t" << s.scope << "\t\t" << s.address << endl;
        }
        cout << "----------------------------------------------\n";
    }
};

int main() {
    SymbolTable st;
    int choice;

    while (true) {
        cout << "\n--- SYMBOL TABLE OPERATIONS ---\n";
        cout << "1. Insert Identifier\n";
        cout << "2. Modify Identifier\n";
        cout << "3. Delete Identifier\n";
        cout << "4. Display Symbol Table\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: st.insertSymbol(); break;
            case 2: st.modifySymbol(); break;
            case 3: st.deleteSymbol(); break;
            case 4: st.display(); break;
            case 5: cout << "Exiting...\n"; return 0;
            default: cout << "Invalid choice! Try again.\n";
        }
    }
}
