#include <iostream>
#include <string>
using namespace std;

// Action structure
struct Action {
    string type;      // ADD, DELETE, EDIT
    string oldValue;  // previous value
    string newValue;  // new value
};

// Node for Linked List Stack
struct Node {
    Action data;
    Node* next;
};

// Stack implemented using Linked List
class Stack {
private:
    Node* top;

public:
    Stack() {
        top = NULL;
    }

    bool isEmpty() {
        return top == NULL;
    }

    void push(Action act) {
        Node* newNode = new Node();
        newNode->data = act;
        newNode->next = top;
        top = newNode;
    }

    Action pop() {
        Action empty = { "NONE", "", "" };

        if (isEmpty())
            return empty;

        Node* temp = top;
        Action act = top->data;
        top = top->next;
        delete temp;
        return act;
    }

    // Clear the entire stack
    void clear() {
        while (!isEmpty()) {
            pop();
        }
    }
};

int main() {
    // Text stored in Array
    string text[300];
    int textSize = 0;

    Stack undoStack;
    Stack redoStack;

    int choice;
    string line;
    Action act;

    do {
        cout << "\n--- Mini Text Editor ---\n";
        cout << "1. Add Line\n";
        cout << "2. Delete Last Line\n";
        cout << "3. Edit Last Line\n";
        cout << "4. Undo\n";
        cout << "5. Redo\n";
        cout << "6. Show Text\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice; // reads only the number and leaves the newline character ('\n') in the input buffer.
        cin.ignore(); // is used to remove this leftover newline so that getline() works correctly

        switch (choice) {

        case 1: // Add
            if (textSize >= 20) {
                cout << "Text is full!\n";
                break;
            }

            cout << "Enter line: ";
            getline(cin, line);

            text[textSize++] = line;

            act = { "ADD", "", line };
            undoStack.push(act);

            // New action → clear redo stack
            redoStack.clear();

            cout << "\n--- Text Content ---\n";
            for (int i = 0; i < textSize; i++) {
                cout << i + 1 << ": " << text[i] << endl;
            }
            cout << "--- Line added ---\n";
            break;

        case 2: // Delete
            if (textSize == 0) {
                cout << "Nothing to delete.\n";
                break;
            }

            act = { "DELETE", text[textSize - 1], "" };
            undoStack.push(act);
            textSize--;

            // New action → clear redo stack
            redoStack.clear();

            cout << "\n--- Text Content ---\n";
            for (int i = 0; i < textSize; i++) {
                cout << i + 1 << ": " << text[i] << endl;
            }
            cout << "--- Last line deleted ---\n";
            break;

        case 3: // Edit : For Stack (LIFO) 
            if (textSize == 0) {
                cout << "Nothing to edit.\n";
                break;
            }

            cout << "Enter new line: ";
            getline(cin, line);

            act = { "EDIT", text[textSize - 1], line };
            undoStack.push(act);
            text[textSize - 1] = line;

            // New action → clear redo stack
            redoStack.clear();

            cout << "\n--- Text Content ---\n";
            for (int i = 0; i < textSize; i++) {
                cout << i + 1 << ": " << text[i] << endl;
            }

            cout << "--- Line edited ---\n";
            break;

        case 4: // Undo
            if (undoStack.isEmpty()) {
                cout << "Nothing to undo.\n";
                break;
            }

            act = undoStack.pop();
            redoStack.push(act);

            if (act.type == "ADD")
                textSize--;
            else if (act.type == "DELETE")
                text[textSize++] = act.oldValue;
            else if (act.type == "EDIT")
                text[textSize - 1] = act.oldValue;

            cout << "\n--- Text Content ---\n";
            for (int i = 0; i < textSize; i++) {
                cout << i + 1 << ": " << text[i] << endl;
            }
            cout << "--- Undo done ---\n";
            break;

        case 5: // Redo
            if (redoStack.isEmpty()) {
                cout << "Nothing to redo.\n";
                break;
            }

            act = redoStack.pop();
            undoStack.push(act);

            if (act.type == "ADD")
                text[textSize++] = act.newValue;
            else if (act.type == "DELETE")
                textSize--;
            else if (act.type == "EDIT")
                text[textSize - 1] = act.newValue;
            cout << "\n--- Text Content ---\n";
            for (int i = 0; i < textSize; i++) {
                cout << i + 1 << ": " << text[i] << endl;
            }
            cout << "Redo done.\n";
            break;

        case 6: // Show text
            cout << "\n--- Text Content ---\n";
            for (int i = 0; i < textSize; i++) {
                cout << i + 1 << ": " << text[i] << endl;
            }
            break;

        case 0:
            cout << "Program ended.\n";
            break;

        default:
            cout << "Invalid option.\n";
        }

    } while (choice != 0);

    return 0;
}
