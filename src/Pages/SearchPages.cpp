#include "Pages.h"

// main menu  page---------------------------------
bool mainTemplateSearchPage(string& query, clsCategories& categories) {
    clsMainSearchEngine engine(IndexManager);
    while (true) {
        clearScreen();
        vector<clsCategorySearchGroup> results =engine.searchTemplates(query);
        cout << "\n================================\n";
        cout << "          SEARCH RESULTS\n";
        cout << "================================\n\n";
        for (int i = 0; i < (int)(results.size()); i++) {
            clsCategory* category =categories.getCategory(results[i].CategoryID);
            cout << i + 1 << ". " << category->getName() << '\n';
            clsCategoryTemplateIndex* index =IndexManager.getCategoryTemplateIndex(results[i].CategoryID);
            for (int j = 0; j < (int)(results[i].Templates.size()); j++) {
                clsTemplate* T = index->getTemplate(results[i].Templates[j].TemplateIndex);
                cout << "   " << i + 1 << "." << j + 1<< " " << T->getFullName() << '\n';
            }
            cout << '\n';
        }
        if (results.empty()) {
            cout << "No matching Templates found.\n\n";
        }
        int searchAgain = (int)(results.size()) + 1;
        int returnPrevious = (int)(results.size()) + 2;
        cout << searchAgain << ". Search Again\n";
        cout << returnPrevious << ". Return to Previous\n\n";
        cout << "Choose an option: ";
        string choice;
        cin >> choice;
        if (choice == to_string(searchAgain)) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nEnter Search Query: ";
            getline(cin, query);
            continue;
        }
        if (choice == to_string(returnPrevious))
            return false;
        size_t dot = choice.find('.');
        int categoryChoice = stoi(choice.substr(0, dot));
        if (categoryChoice < 1 ||categoryChoice > (int)(results.size())) {
            continue;
        }
        clsCategorySearchGroup group = results[categoryChoice - 1];
        clsCategory* category = categories.getCategory(group.CategoryID);
        if (dot == string::npos) {
            return categoryPage(categories, group.CategoryID);
        }
        int templateChoice = stoi(choice.substr(dot + 1));
        if (templateChoice < 1 ||templateChoice > (int)(group.Templates.size())) {
            continue;
        }
        clsCategoryTemplateIndex* index =IndexManager.getCategoryTemplateIndex(group.CategoryID);
        clsTemplate* T = index->getTemplate(group.Templates[templateChoice - 1].TemplateIndex);
        if (displayTemplatePage(category->getName(), *T))
            return true;
        return categoryPage(categories, group.CategoryID);
    }
}
bool mainProblemSearchPage(string& query) {
    clsMainSearchEngine engine(IndexManager);
    while (true) {
        clearScreen();
        vector<clsDaySearchGroup> results =
            engine.searchProblems(query);
        cout << "\n================================\n";
        cout << "          SEARCH RESULTS\n";
        cout << "================================\n\n";
        for (int i = 0; i < (int)(results.size()); i++) {
            cout << i + 1 << ". " << results[i].Date << "\n\n";
            clsDay day = clsDayStorage::loadDay(results[i].Date);
            for (clsProblemMatch match : results[i].Problems) {
                clsProblem* P = day.getProblem(match.ProblemID);
                cout << "Problem " << P->getId() << "\n\n";
                cout << "Problem Link: " << P->getLink() << "\n\n";
                cout << "State: " << P->getState() << "\n\n";
                if (P->getState() != "Upsolve") {
                    cout << "Time (minutes): " << P->getTime() << "\n\n";
                    cout << "Topic: " << P->getTopic() << "\n\n";
                    cout << "Notes: " << P->getNotes() << "\n\n";
                }
                cout << "--------------------------------\n\n";
            }
        }
        if (results.empty()) {
            cout << "No matching Problems found.\n\n";
        }
        int searchAgain = (int)(results.size()) + 1;
        int returnPrevious = (int)(results.size()) + 2;
        cout << searchAgain << ". Search Again\n";
        cout << returnPrevious << ". Return to Previous\n\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == searchAgain) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nEnter Search Query: ";
            getline(cin, query);
            continue;
        }
        if (choice == returnPrevious)return false;
        if (choice >= 1 && choice <= (int)(results.size())) {
            if (dayPage(results[choice - 1].Date))
                return true;
            return dailyTrackerPage();
        }
    }
}
void mainSearchPage() {
    clsCategories categories = clsCategoriesStorage::loadCategories();
    while (true) {
        clearScreen();
        cout << "================================\n";
        cout << "             SEARCH\n";
        cout << "================================\n\n";
        string query;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Search Query: ";
        getline(cin, query);
        while (true) {
            cout << "\n--------------------------------\n\n";
            cout << "1. Templates\n";
            cout << "2. Problems\n";
            cout << "3. Return to Main Menu\n\n";
            cout << "Choose an option: ";
            int choice;
            cin >> choice;
            if (choice == 1) {
                if (mainTemplateSearchPage(query, categories))
                    return;
            }
            else if (choice == 2) {
                if (mainProblemSearchPage(query))
                    return;
            }
            else if (choice == 3) {
                return;
            }
        }
    }
}
