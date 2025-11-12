#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct MemoryBlock {
    string name;     // variable or array name
    string type;     // data type
    int size;        // memory size in bytes
    int startAddr;   // starting address
    int endAddr;     // ending address
};

class StackMemory {
    vector<MemoryBlock> stack;
    int top;          // top of the stack (current memory address)
    int maxSize;      // total stack size (bytes)

public:
    StackMemory(int size) {
        maxSize = size;
        top = 0;
    }

    // Function to allocate a simple variable
    void allocateVariable() {
        MemoryBlock m;
        cout << "Enter Variable Name: ";
        cin >> m.name;
        cout << "Enter Data Type (int/float/char/double): ";
        cin >> m.type;

        if (m.type == "int") m.size = 4;
        else if (m.type == "float") m.size = 4;
        else if (m.type == "char") m.size = 1;
        else if (m.type == "double") m.size = 8;
        else {
            cout << "Unknown data type!\n";
            return;
        }

        if (top + m.size > maxSize) {
            cout << "Memory Overflow! Not enough stack space.\n";
            return;
        }

        m.startAddr = top;
        m.endAddr = top + m.size - 1;
        top += m.size;
        stack.push_back(m);
        cout << "Variable '" << m.name << "' allocated at [" << m.startAddr << " - " << m.endAddr << "]\n";
    }

    // Function to allocate an array
    void allocateArray() {
        MemoryBlock m;
        int elements;
        cout << "Enter Array Name: ";
        cin >> m.name;
        cout << "Enter Data Type (int/float/char/double): ";
        cin >> m.type;
        cout << "Enter Number of Elements: ";
        cin >> elements;

        if (m.type == "int") m.size = 4 * elements;
        else if (m.type == "float") m.size = 4 * elements;
        else if (m.type == "char") m.size = 1 * elements;
        else if (m.type == "double") m.size = 8 * elements;
        else {
            cout << "Unknown data type!\n";
            return;
        }

        if (top + m.size > maxSize) {
            cout << "Memory Overflow! Not enough stack space.\n";
            return;
        }

        m.startAddr = top;
        m.endAddr = top + m.size - 1;
        top += m.size;
        stack.push_back(m);
        cout << "Array '" << m.name << "' allocated at [" << m.startAddr << " - " << m.endAddr << "]\n";
    }

    // Function to deallocate (pop) the last variable/array (LIFO - stack behavior)
    void deallocate() {
        if (stack.empty()) {
            cout << "Stack is empty. Nothing to deallocate.\n";
            return;
        }

        MemoryBlock m = stack.back();
        stack.pop_back();
        top = m.startAddr;  // reset top to start of the removed block
        cout << "Deallocated '" << m.name << "' (" << m.type << ") from [" << m.startAddr << " - " << m.endAddr << "]\n";
    }

    // Display current memory stack
    void display() {
        if (stack.empty()) {
            cout << "No memory allocated yet.\n";
            return;
        }

        cout << "\n----------- STACK MEMORY STATUS -----------\n";
        cout << "Name\tType\tSize\tStart\tEnd\n";
        cout << "-------------------------------------------\n";
        for (auto &m : stack) {
            cout << m.name << "\t" << m.type << "\t" << m.size 
                 << "\t" << m.startAddr << "\t" << m.endAddr << endl;
        }
        cout << "-------------------------------------------\n";
        cout << "Used: " << top << " bytes / " << maxSize << " bytes total\n";
    }
};

int main() {
    int size;
    cout << "Enter total stack size (in bytes): ";
    cin >> size;

    StackMemory sm(size);
    int choice;

    while (true) {
        cout << "\n--- STACK MEMORY OPERATIONS ---\n";
        cout << "1. Allocate Variable\n";
        cout << "2. Allocate Array\n";
        cout << "3. Deallocate Last\n";
        cout << "4. Display Memory Status\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: sm.allocateVariable(); break;
            case 2: sm.allocateArray(); break;
            case 3: sm.deallocate(); break;
            case 4: sm.display(); break;
            case 5: cout << "Exiting...\n"; return 0;
            default: cout << "Invalid choice! Try again.\n";
        }
    }
}
