#include "Utilities.h"

// Useful functions------------------------------------------------------------------------
string getCurrentDate() {
    SYSTEMTIME currentTime;
    GetLocalTime(&currentTime);
    stringstream date;
    date << setfill('0')
         << setw(2) << currentTime.wDay << "-"
         << setw(2) << currentTime.wMonth << "-"
         << currentTime.wYear;
    return date.str();
}
string normalizeText(string text) {
    for (char& c : text) {
        c = tolower(c);
        if (c == ' ') {
            c = '_';
        }
    }
    return text;
}
string readMultiLineContent() {
    string content, line;
    while (getline(cin, line)) {
        if (line == "00") {
            break;
        }
        content += line + '\n';
    }return content;}
void clearScreen() {system("cls");}
