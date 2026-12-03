#include "Pages.h"

void mainMenuPage() {
    while (true) {
        clearScreen();
        cout << "+------------------------------------------------+\n";
        cout << "|       Competitive Programming Workspace        |\n";
        cout << "+------------------------------------------------+\n\n";

        cout << "              +------------------+\n";
        cout << "              |    MAIN MENU     |\n";
        cout << "              +------------------+\n\n";

        cout << "  [1]  Template Manager\n";
        cout << "  [2]  Daily Tracker\n";
        cout << "  [3]  Search\n";
        cout << "  [4]  Exit\n\n";

        cout << "--------------------------------------------------\n\n";
        cout << "  Choose an option: > ";
        int choice;
        cin >> choice;
        if (choice == 1) {
            templateManagerPage();
        }
        else if (choice == 2) {
            dailyTrackerPage();
        }
        else if (choice == 3) {
            mainSearchPage();
        }
        else if (choice == 4) {
            return;}
        else {
            cout << "\nInvalid choice. Please try again.\n\n";
        }
    }
}
