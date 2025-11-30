#ifndef EDITOR_H
#define EDITOR_H

#include <string>
using namespace std;

void loadFile(const string& filename, char**& lines, int& lineCount);
void saveFile(const string& filename, char** lines, int lineCount);

void showFile(char** lines, int lineCount);
void appendLine(char**& lines, int& lineCount);
void editLine(char** lines, int lineCount);
void deleteLine(char**& lines, int& lineCount);
void insertBefore(char**& lines, int& lineCount);
void insertAfter(char**& lines, int& lineCount);

#endif
