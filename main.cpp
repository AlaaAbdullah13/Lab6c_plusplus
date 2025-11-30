#include <iostream>
#include "editor.h"
using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: ./editor <filename>\n";
        return 1;
    }

    string filename = argv[1];

    char** lines;
    int lineCount = 0;

    loadFile(filename, lines, lineCount);

    if (lineCount == 0) {
        cout << "New file created. Start writing (END to stop):\n";
        appendLine(lines, lineCount);
        saveFile(filename, lines, lineCount);
    } else {
        cout << "File loaded successfully.\n";
        showFile(lines, lineCount);
    }

    while (true) {
        cout << "\n===== MENU =====\n";
        cout << "1- Edit line\n";
        cout << "2- Delete line\n";
        cout << "3- Insert BEFORE line\n";
        cout << "4- Insert AFTER line\n";
        cout << "5- Append text\n";
        cout << "6- Show file\n";
        cout << "7- Exit\n";
        cout << "Choose: ";

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: editLine(lines, lineCount); break;
            case 2: deleteLine(lines, lineCount); break;
            case 3: insertBefore(lines, lineCount); break;
            case 4: insertAfter(lines, lineCount); break;
            case 5: appendLine(lines, lineCount); break;
            case 6: showFile(lines, lineCount); break;
            case 7: saveFile(filename, lines, lineCount); goto END;
            default: cout << "Invalid.\n";
        }

        saveFile(filename, lines, lineCount);
    }

END:

    for (int i = 0; i < lineCount; i++) {
        delete[] lines[i];
    }
    delete[] lines;

    return 0;
}
