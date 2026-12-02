#include <iostream>
#include <string>
#include <windows.h>
#include "Stacks.h"

using namespace std;

// prints a line (and optional prompt) centered in the console
void printCenter(string line, bool newLine = true) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    int width = 80;

    if (GetConsoleScreenBufferInfo(console, &info)) {
        width = info.srWindow.Right - info.srWindow.Left + 1;
    }

    int pad = (width - (int)line.length()) / 2;
    if (pad < 0) {
        pad = 0;
    }
    for (int i = 0; i < pad; i++) {
        cout << " ";
    }
    cout << line;
    if (newLine) {
        cout << endl;
    }
}

void runDelimiterCheck() {
    cout << endl;
    printCenter("========================================");
    printCenter("     TASK A: DELIMITER VALIDATOR");
    printCenter("========================================");
    cout << endl;

    string test1 = "if (arr[0] == {1, 2}) { return true; }";
    string test2 = "while (x < 10] { x++; }";
    string test3 = "void func(int a {";

    if (isBalanced(test1))
        printCenter("[OK]  \"" + test1 + "\" -> BALANCED");
    else
        printCenter("[ERR] \"" + test1 + "\" -> UNBALANCED");

    if (isBalanced(test2))
        printCenter("[OK]  \"" + test2 + "\" -> BALANCED");
    else
        printCenter("[ERR] \"" + test2 + "\" -> UNBALANCED (Mismatched bracket)");

    if (isBalanced(test3))
        printCenter("[OK]  \"" + test3 + "\" -> BALANCED");
    else
        printCenter("[ERR] \"" + test3 + "\" -> UNBALANCED (Unclosed delimiter)");

    cout << endl;
    printCenter("Press Enter to return to the menu...", false);
    cin.get();
}

void runUndoManager(StringStack& history) {
    int option = 0;

    while (option != 4) {
        cout << endl;
        printCenter("========================================");
        printCenter("       TASK B: UNDO ACTION MANAGER");
        printCenter("========================================");
        printCenter("  [1] Perform Action                    ");
        printCenter("  [2] Undo Last Action                  ");
        printCenter("  [3] Peek Most Recent Action           ");
        printCenter("  [4] Back to Main Menu                 ");
        printCenter("----------------------------------------");
        printCenter("Select an option (1-4): ", false);

        if (!(cin >> option)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << endl;
            printCenter("Please enter a valid number (1-4).");
            continue;
        }
        cin.ignore(1000, '\n');
        cout << endl;

        if (option == 1) {
            string act;
            printCenter("Enter action description: ", false);
            getline(cin, act);
            if (act.empty()) {
                printCenter("Action cannot be empty.");
            }
            else {
                history.push(act);
                printCenter("Recorded: \"" + act + "\"");
            }
        }
        else if (option == 2) {
            string lastAct;
            if (history.pop(lastAct)) {
                printCenter("Undid action: \"" + lastAct + "\"");
            }
            else {
                printCenter("Nothing to undo (Stack Underflow prevented).");
            }
        }
        else if (option == 3) {
            string topAct;
            if (history.peek(topAct)) {
                printCenter("Most recent action: \"" + topAct + "\"");
            }
            else {
                printCenter("Undo stack is currently empty.");
            }
        }
        else if (option == 4) {
            printCenter("Returning to main menu...");
        }
        else {
            printCenter("Invalid choice. Please pick 1 through 4.");
        }
    }
}

int main() {
    StringStack history;
    int choice = 0;

    while (choice != 3) {
        cout << endl;
        printCenter("========================================");
        printCenter("   BALANCED DELIMITER & UNDO VALIDATOR");
        printCenter("========================================");
        printCenter("  [1] Run Delimiter Validator (Task A)  ");
        printCenter("  [2] Open Undo Action Manager (Task B) ");
        printCenter("  [3] Exit Program                      ");
        printCenter("----------------------------------------");
        printCenter("Enter choice: ", false);

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << endl;
            printCenter("Invalid input. Please enter 1, 2, or 3.");
            continue;
        }
        cin.ignore(1000, '\n');

        if (choice == 1) {
            runDelimiterCheck();
        }
        else if (choice == 2) {
            runUndoManager(history);
        }
        else if (choice == 3) {
            cout << endl;
            printCenter("Exiting program. Goodbye!");
            cout << endl;
        }
        else {
            cout << endl;
            printCenter("Please choose 1, 2, or 3.");
        }
    }

    return 0;
}