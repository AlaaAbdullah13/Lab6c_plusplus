#include "editor.h"
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

const int MAX_LINES = 1000;
const int MAX_LEN   = 256;

void loadFile(const string& filename, char**& lines, int& lineCount) {
    ifstream file(filename);
    lines = new char*[MAX_LINES];
    lineCount = 0;

    if (!file.good()) {
        ofstream create(filename); 
        create.close();
        return;
    }

    string temp;
    while (getline(file, temp)) {
        lines[lineCount] = new char[MAX_LEN];
        strcpy(lines[lineCount], temp.c_str());
        lineCount++;
    }
    file.close();
}

void saveFile(const string& filename, char** lines, int lineCount) {
    ofstream file(filename, ios::trunc);
    for (int i = 0; i < lineCount; i++) {
        file << lines[i] << "\n";
    }
    file.close();
    cout << "[Auto-Saved]\n";
}

void showFile(char** lines, int lineCount) {
    cout << "\n------ FILE CONTENT ------\n";
    if (lineCount == 0) cout << "(empty file)\n";

    for (int i = 0; i < lineCount; i++) {
        cout << i + 1 << ": " << lines[i] << endl;
    }
    cout << "--------------------------\n";
}

void appendLine(char**& lines, int& lineCount) {
    cout << "Write text (END to stop):\n";
    string temp;
    while (true) {
        getline(cin, temp);
        if (temp == "END") break;

        lines[lineCount] = new char[MAX_LEN];
        strcpy(lines[lineCount], temp.c_str());
        lineCount++;
    }
}

void editLine(char** lines, int lineCount) {
    int n;
    cout << "Edit line number: ";
    cin >> n; cin.ignore();

    if (n < 1 || n > lineCount) {
        cout << "Invalid line.\n";
        return;
    }

    cout << "New text: ";
    string temp;
    getline(cin, temp);

    delete[] lines[n - 1];
    lines[n - 1] = new char[MAX_LEN];
    strcpy(lines[n - 1], temp.c_str());
}

void deleteLine(char**& lines, int& lineCount) {
    int n;
    cout << "Delete line number: ";
    cin >> n; cin.ignore();

    if (n < 1 || n > lineCount) {
        cout << "Invalid line.\n";
        return;
    }

    delete[] lines[n - 1];

    for (int i = n - 1; i < lineCount - 1; i++) {
        lines[i] = lines[i + 1];
    }

    lineCount--;
}

void insertBefore(char**& lines, int& lineCount) {
    int n;
    cout << "Insert BEFORE line: ";
    cin >> n; cin.ignore();

    if (n < 1 || n > lineCount + 1) {
        cout << "Invalid line.\n";
        return;
    }

    for (int i = lineCount; i >= n; i--) {
        lines[i] = lines[i - 1];
    }

    string temp;
    cout << "Text: ";
    getline(cin, temp);

    lines[n - 1] = new char[MAX_LEN];
    strcpy(lines[n - 1], temp.c_str());
    lineCount++;
}

void insertAfter(char**& lines, int& lineCount) {
    int n;
    cout << "Insert AFTER line: ";
    cin >> n; cin.ignore();

    if (n < 1 || n > lineCount) {
        cout << "Invalid line.\n";
        return;
    }

    for (int i = lineCount; i > n; i--) {
        lines[i] = lines[i - 1];
    }

    string temp;
    cout << "Text: ";
    getline(cin, temp);

    lines[n] = new char[MAX_LEN];
    strcpy(lines[n], temp.c_str());
    lineCount++;
}
