#include "Pages.h"
namespace {
    const int UI_WIDTH = 50;
    string capitalizeFirst(string text) {
        transform(text.begin(), text.end(), text.begin(),
                  [](unsigned char c) { return tolower(c); });
        if (!text.empty()) text[0] = toupper((unsigned char)text[0]);
        return text;
    }

    void uiHeader(const string& title) {
        string text = capitalizeFirst(title);
        int left = (UI_WIDTH - text.size()) / 2;
        int right = UI_WIDTH - text.size() - left;

        cout << "+" << string(UI_WIDTH, '-') << "+\n";
        cout << "|" << string(left, ' ') << text << string(right, ' ') << "|\n";
        cout << "+" << string(UI_WIDTH, '-') << "+\n\n";
    }

    void uiSection(const string& title) {
        string text = capitalizeFirst(title);
        int sectionWidth = text.size() + 4;
        int padding = (UI_WIDTH - sectionWidth) / 2;
        cout << "\n";
        cout << string(padding, ' ') << "+" << string(sectionWidth, '-') << "+\n";
        cout << string(padding, ' ') << "|  " << text << "  |\n";
        cout << string(padding, ' ') << "+" << string(sectionWidth, '-') << "+\n\n";
    }
    void uiOption(const string& number, const string& text) {
        cout << "  [" << number << "]  " << text << '\n';
    }
    void uiPrompt(const string& text = "Choose an option: ") {
      if (text !="Enter search query: ")  cout << "\n" << string(UI_WIDTH, '-') << "\n\n";
        cout << "  " << text << "> ";
    }
}
// main menu page ---------------------------------

bool mainTemplateSearchPage(string& query, clsCategories& categories) {
    clsMainSearchEngine engine(IndexManager);

    while (true) {
        clearScreen();

        vector<clsCategorySearchGroup> results =
            engine.searchTemplates(query);

        uiHeader("Template Search Results");

        cout << "  Search Query: " << query << "\n\n";

        if (results.empty()) {
            cout << "  No matching Templates found.\n\n";
        }

        for (int i = 0; i < (int)(results.size()); i++) {
            clsCategory* category =
                categories.getCategory(results[i].CategoryID);

            uiOption(to_string(i + 1), category->getName());

            clsCategoryTemplateIndex* index =
                IndexManager.getCategoryTemplateIndex(results[i].CategoryID);

            for (int j = 0; j < (int)(results[i].Templates.size()); j++) {
                clsTemplate* T = index->getTemplate(
                    results[i].Templates[j].TemplateIndex
                );

                cout << "       [" << i + 1 << "." << j + 1 << "]  "
                     << T->getFullName() << '\n';
            }

            cout << '\n';
        }

        int searchAgain = (int)(results.size()) + 1;
        int returnPrevious = (int)(results.size()) + 2;

        uiOption(to_string(searchAgain), "Search Again");
        uiOption(to_string(returnPrevious), "Return to Previous");

        uiPrompt();

        string choice;
        cin >> choice;

        if (choice == to_string(searchAgain)) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            uiPrompt("Enter search query: ");
            getline(cin, query);
            continue;
        }

        if (choice == to_string(returnPrevious))
            return false;

        size_t dot = choice.find('.');
        int categoryChoice = stoi(choice.substr(0, dot));

        if (categoryChoice < 1 ||
            categoryChoice > (int)(results.size())) {
            continue;
        }

        clsCategorySearchGroup group = results[categoryChoice - 1];

        clsCategory* category = categories.getCategory(group.CategoryID);

        if (dot == string::npos) {
            return categoryPage(categories, group.CategoryID);
        }

        int templateChoice = stoi(choice.substr(dot + 1));

        if (templateChoice < 1 ||
            templateChoice > (int)(group.Templates.size())) {
            continue;
        }

        clsCategoryTemplateIndex* index =
            IndexManager.getCategoryTemplateIndex(group.CategoryID);

        clsTemplate* T = index->getTemplate(
            group.Templates[templateChoice - 1].TemplateIndex
        );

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

        uiHeader("Problem Search Results");

        cout << "  Search Query: " << query << "\n\n";

        if (results.empty()) {
            cout << "  No matching Problems found.\n\n";
        }

        for (int i = 0; i < (int)(results.size()); i++) {
            uiOption(to_string(i + 1), results[i].Date);

            clsDay day = clsDayStorage::loadDay(results[i].Date);

            for (clsProblemMatch match : results[i].Problems) {
                clsProblem* P = day.getProblem(match.ProblemID);

                uiSection("Problem " + to_string(P->getId()));

                cout << "  Problem Link: " << P->getLink() << "\n\n";
                cout << "  State: " << P->getState() << "\n\n";

                if (P->getState() != "Upsolve") {
                    cout << "  Time (minutes): " << P->getTime() << "\n\n";
                    cout << "  Topic: " << P->getTopic() << "\n\n";
                    cout << "  Notes: " << P->getNotes() << "\n\n";
                }
            }
        }

        int searchAgain = (int)(results.size()) + 1;
        int returnPrevious = (int)(results.size()) + 2;

        uiOption(to_string(searchAgain), "Search Again");
        uiOption(to_string(returnPrevious), "Return to Previous");

        uiPrompt();

        int choice;
        cin >> choice;

        if (choice == searchAgain) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            uiPrompt("Enter search query: ");
            getline(cin, query);
            continue;
        }

        if (choice == returnPrevious)
            return false;

        if (choice >= 1 && choice <= (int)(results.size())) {
            if (dayPage(results[choice - 1].Date))
                return true;

            return dailyTrackerPage();
        }
    }
}

void mainSearchPage() {
    clsCategories categories = clsCategoriesStorage::loadCategories();

    string query;

    clearScreen();
    uiHeader("Search");

    uiPrompt("Enter search query: ");
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, query);

    while (true) {
        clearScreen();

        uiHeader("Search");

        cout << "  Search Query: " << query << "\n\n";

        uiSection("Search Type");

        uiOption("1", "Templates");
        uiOption("2", "Problems");
        uiOption("3", "Return to Main Menu");

        uiPrompt();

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