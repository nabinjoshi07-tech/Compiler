#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Symbol {
    string name;
    string type;
    int address;
};

class SymbolTable {
    vector<Symbol> table;

public:
    // Insert a new symbol
    void insertSymbol() {
        Symbol sym;
        cout << "Enter Symbol Name: ";
        cin >> sym.name;
        cout << "Enter Type (int/float/char/etc): ";
        cin >> sym.type;
        cout << "Enter Address: ";
        cin >> sym.address;

        // Check if already exists
        for (auto &s : table) {
            if (s.name == sym.name) {
                cout << "Symbol already exists!\n";
                return;
            }
        }

        table.push_back(sym);
        cout << "Symbol inserted successfully.\n";
    }

    // Modify an existing symbol
    void modifySymbol() {
        string name;
        cout << "Enter Symbol Name to Modify: ";
        cin >> name;
        for (auto &s : table) {
            if (s.name == name) {
                cout << "Enter New Type: ";
                cin >> s.type;
                cout << "Enter New Address: ";
                cin >> s.address;
                cout << "Symbol modified successfully.\n";
                return;
            }
        }
        cout << "Symbol not found!\n";
    }

    // Delete a symbol
    void deleteSymbol() {
        string name;
        cout << "Enter Symbol Name to Delete: ";
        cin >> name;
        for (auto it = table.begin(); it != table.end(); ++it) {
            if (it->name == name) {
                table.erase(it);
                cout << "Symbol deleted successfully.\n";
                return;
            }
        }
        cout << "Symbol not found!\n";
    }

    // Display the symbol table
    void display() {
        if (table.empty()) {
            cout << "Symbol Table is empty.\n";
            return;
        }
        cout << "\n---------------- SYMBOL TABLE ----------------\n";
        cout << "Name\tType\tAddress\n";
        cout << "----------------------------------------------\n";
        for (auto &s : table) {
            cout << s.name << "\t" << s.type << "\t" << s.address << endl;
        }
        cout << "----------------------------------------------\n";
    }
};

int main() {
    SymbolTable st;
    int choice;

    while (true) {
        cout << "\n--- SYMBOL TABLE OPERATIONS ---\n";
        cout << "1. Insert Symbol\n";
        cout << "2. Modify Symbol\n";
        cout << "3. Delete Symbol\n";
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
