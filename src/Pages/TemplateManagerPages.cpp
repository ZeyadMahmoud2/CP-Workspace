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
        cout << "\n" << string(UI_WIDTH, '-') << "\n\n";
        cout << "  " << text << "> ";
    }
    string trimInput(string text) {
        size_t first = text.find_first_not_of(" \t\r\n");

        if (first == string::npos) {
            return "";
        }

        size_t last = text.find_last_not_of(" \t\r\n");

        return text.substr(first, last - first + 1);
    }

    string cleanPathInput(string path) {
        path = trimInput(path);

        if (path.size() >= 2 &&
            path.front() == '"' &&
            path.back() == '"') {

            path = path.substr(1, path.size() - 2);
            }

        return path;
    }
}
// template pages -------------------

bool displayTemplatePage(string categoryName, clsTemplate T);
bool categoryPage(clsCategories& categories, int categoryId);

bool templateSearchPage(clsCategories& categories) {
    clsCategoriesSearchEngine engine(IndexManager);
    while (true) {
        clearScreen();
        uiHeader("Global Search");

        string query;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        uiPrompt("Enter search query: ");
        getline(cin, query);

        vector<clsCategorySearchGroup> results = engine.search(query);

        uiSection("Search Results");

        for (int i = 0; i < (int)(results.size()); i++) {
            clsCategory* category = categories.getCategory(results[i].CategoryID);
            uiOption(to_string(i + 1), category->getName());

            clsCategoryTemplateIndex* index =
                IndexManager.getCategoryTemplateIndex(results[i].CategoryID);

            for (int j = 0; j < (int)(results[i].Templates.size()); j++) {
                clsTemplate* T = index->getTemplate(
                    results[i].Templates[j].TemplateIndex
                );

                cout << "      [" << i + 1 << "." << j + 1 << "]  "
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

        if (choice == to_string(searchAgain)) continue;
        if (choice == to_string(returnPrevious)) return false;

        size_t dot = choice.find('.');
        int categoryChoice = stoi(choice.substr(0, dot));

        if (categoryChoice < 1 || categoryChoice > (int)(results.size())) {
            continue;
        }

        clsCategorySearchGroup group = results[categoryChoice - 1];
        clsCategory* category = categories.getCategory(group.CategoryID);

        if (dot == string::npos) {
            if (categoryPage(categories, group.CategoryID))
                return true;

            return false;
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

        if (categoryPage(categories, group.CategoryID))
            return true;

        return false;
    }
}

void addCategoryPage(clsCategories& categories) {
    clearScreen();
    uiHeader("Add Category");

    string name;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "  Enter category name: ";
    getline(cin, name);

    int id = clsCategoriesStorage::addCategory(categories, name);

    if (id == -1) {
        cout << "\n  Category already exists.\n";
        return;
    }

    IndexManager.addCategory(id);
    cout << "\n  Category added successfully.\n";
}

void editCategoriesPage(clsCategories& categories) {
    while (true) {
        clearScreen();
        uiHeader("Edit Category");

        uiOption("1", "Rename Category");
        uiOption("2", "Delete Category");
        uiOption("3", "Return to Previous");

        vector<clsCategory> list = categories.getCategories();

        uiSection("Categories");

        for (int i = 0; i < (int)(list.size()); i++) {
            uiOption(to_string(i + 4), list[i].getName());
        }

        uiPrompt();

        int choice;
        cin >> choice;

        if (choice == 3) {
            return;
        }

        if (choice != 1 && choice != 2) {
            continue;
        }

        if (list.empty()) {
            cout << "\n  No categories available.\n";
            continue;
        }

        uiPrompt("Choose a category: ");

        int categoryChoice;
        cin >> categoryChoice;

        if (categoryChoice < 4 ||
            categoryChoice - 4 >= (int)(list.size())) {
            continue;
        }

        int categoryId = list[categoryChoice - 4].getId();

        if (choice == 1) {
            string newName;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\n  Enter new category name: ";
            getline(cin, newName);

            if (IndexManager.renameCategory(categories, categoryId, newName)) {
                cout << "\n  Category renamed successfully.\n";
            }
            else {
                cout << "\n  Category name already exists.\n";
            }
        }
        else {
            if (IndexManager.deleteCategory(categories, categoryId)) {
                cout << "\n  Category deleted successfully.\n";
            }
        }
    }
}

bool categorySearchPage(int categoryId, string categoryName) {
    clsCategoryTemplateIndex* index =
        IndexManager.getCategoryTemplateIndex(categoryId);

    if (index == nullptr) return false;

    clsTemplateSearchEngine engine(*index);

    while (true) {
        clearScreen();
        uiHeader("Category Search");

        string query;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        uiPrompt("Enter search query: ");
        getline(cin, query);

        vector<clsTemplateMatch> matches = engine.search(query);

        uiSection("Search Results");

        if (matches.empty()) {
            cout << "  No matching templates found.\n\n";
        }

        for (int i = 0; i < (int)(matches.size()); i++) {
            clsTemplate* T = index->getTemplate(matches[i].TemplateIndex);
            uiOption(to_string(i + 1), T->getFullName());
        }

        int searchAgain = (int)(matches.size()) + 1;
        int returnPrevious = (int)(matches.size()) + 2;

        uiOption(to_string(searchAgain), "Search Again");
        uiOption(to_string(returnPrevious), "Return to Previous");

        uiPrompt();

        int choice;
        cin >> choice;

        if (choice == searchAgain) continue;
        if (choice == returnPrevious) return false;

        if (choice < 1 || choice > (int)(matches.size())) {
            continue;
        }

        clsTemplate* T = index->getTemplate(
            matches[choice - 1].TemplateIndex
        );

        if (displayTemplatePage(categoryName, *T))
            return true;

        return false;
    }
}

void addTemplatePage(clsCategories& categories, int categoryId) {
    clsCategory* category = categories.getCategory(categoryId);
    if (category == nullptr) return;

    while (true) {
        clearScreen();
        uiHeader("Add Template");

        uiOption("1", "New");
        uiOption("2", "Add File");
        uiOption("3", "Return to Previous");

        uiPrompt();

        int choice;
        cin >> choice;

        if (choice == 3) {
            return;
        }

        if (choice == 1) {
            string fileName;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\n  Enter file name: ";
            getline(cin, fileName);

            fs::path path(fileName);
            clsTemplate T(path.stem().string(), path.extension().string());

            uiSection("Template Content");

            cout << "  Type 00 on a separate line to finish.\n\n";

            string content = readMultiLineContent();

            if (IndexManager.addTemplate(*category, T, content)) {
                cout << "\n  Template created successfully.\n";
            }
            else {
                cout << "\n  A Template with this name already exists.\n";
            }
        }
        else if (choice == 2) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            while (true) {
                string sourcePath, newName;

                cout << "\n  Enter original file path: ";
                getline(cin, sourcePath);

                sourcePath = cleanPathInput(sourcePath);

                fs::path source(sourcePath);
                error_code error;

                if (!fs::is_regular_file(source, error) || error) {
                    cout << "\n  Invalid File Path. Please try again.\n";
                    continue;
                }

                cout << "  Enter new file name: ";
                getline(cin, newName);

                newName = trimInput(newName);

                if (newName.empty() ||
                    newName.find_first_of("\\/:*?\"<>|") != string::npos) {
                    cout << "\n  Invalid File Name. Please try again.\n";
                    continue;
                    }

                clsTemplate T(newName, source.extension().string());

                if (IndexManager.importTemplate(*category, source, T)) {
                    cout << "\n  Template imported successfully.\n";
                    break;
                }

                cout << "\n  Unable to import Template. "
                        "Check whether the name already exists "
                        "or the file could not be copied.\n";
            }
        }
    }
}

void editTemplatePage(clsCategories& categories, int categoryId) {
    clsCategory* category = categories.getCategory(categoryId);
    if (category == nullptr) return;

    while (true) {
        clearScreen();
        uiHeader("Edit Template");

        uiOption("1", "Rename Template");
        uiOption("2", "Remove Template");
        uiOption("3", "Edit");
        uiOption("4", "Return to Previous");

        uiPrompt();

        int choice;
        cin >> choice;

        if (choice == 4) return;
        if (choice < 1 || choice > 3) continue;

        vector<clsTemplate> templates = category->getTemplates();

        if (templates.empty()) {
            cout << "\n  No Templates available.\n";
            continue;
        }

        uiSection("Templates");

        for (int i = 0; i < (int)(templates.size()); i++) {
            uiOption(to_string(i + 1), templates[i].getName());
        }

        uiPrompt("Choose a template: ");

        int templateChoice;
        cin >> templateChoice;

        if (templateChoice < 1 ||
            templateChoice > (int)(templates.size())) {
            continue;
        }

        clsTemplate* T = category->getTemplate(
      templates[templateChoice - 1].getFullName()
  );

        if (T == nullptr) {
            cout << "\n  Template not found.\n";
            continue;
        }
        if (choice == 1) {
            string newName;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\n  Enter new template name: ";
            getline(cin, newName);

            if (IndexManager.renameTemplate(*category, *T, newName)) {
                cout << "\n  Template renamed successfully.\n";
            }
            else {
                cout << "\n  A Template with this name already exists.\n";
            }
        }
        else if (choice == 2) {
            IndexManager.deleteTemplate(*category, *T);
            cout << "\n  Template deleted successfully.\n";
        }
        else if (choice == 3) {
            uiSection("Current Content");

            cout << clsTemplateStorage::readTemplate(category->getName(), *T);

            uiSection("New Content");

            cout << "  Type 00 on a separate line to finish.\n\n";

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            string content = readMultiLineContent();

            IndexManager.editTemplate(*category, *T, content);

            cout << "\n  Template updated successfully.\n";
        }
    }
}

bool displayTemplatePage(string categoryName, clsTemplate T) {
    while (true) {
        clearScreen();
        uiHeader("Display Template");

        cout << "  Template: " << T.getName() << "\n\n";

        uiSection("Template Content");

        cout << clsTemplateStorage::readTemplate(categoryName, T);

        cout << "\n";

        uiOption("1", "Return to Previous Page");
        uiOption("2", "Return to Main Menu");

        uiPrompt();

        int choice;
        cin >> choice;

        if (choice == 1) return false;
        if (choice == 2) return true;
    }
}

bool categoryPage(clsCategories& categories, int categoryId) {
    while (true) {
        clearScreen();

        clsCategory* category = categories.getCategory(categoryId);
        if (category == nullptr) return false;

        uiHeader(category->getName());

        uiOption("1", "Search");
        uiOption("2", "Add Template");
        uiOption("3", "Edit Template");
        uiOption("4", "Return to Main Menu");

        vector<clsTemplate> templates = category->getTemplates();

        uiSection("Templates");

        for (int i = 0; i < (int)(templates.size()); i++) {
            uiOption(to_string(i + 5), templates[i].getName());
        }

        uiPrompt();

        int choice;
        cin >> choice;

        if (choice == 1) {
            if (categorySearchPage(categoryId, category->getName()))
                return true;
        }
        else if (choice == 2) {
            addTemplatePage(categories, categoryId);
        }
        else if (choice == 3) {
            editTemplatePage(categories, categoryId);
        }
        else if (choice == 4) {
            return true;
        }
        else if (choice >= 5 && choice - 5 < (int)(templates.size())) {
            if (displayTemplatePage(category->getName(), templates[choice - 5]))
                return true;
        }
    }
}

void templateManagerPage() {
    clsCategories categories = clsCategoriesStorage::loadCategories();

    while (true) {
        clearScreen();
        uiHeader("Template Manager");

        uiOption("1", "Search");
        uiOption("2", "Add Category");
        uiOption("3", "Edit Category");
        uiOption("4", "Return to Main Menu");

        vector<clsCategory> list = categories.getCategories();

        uiSection("Categories");

        for (int i = 0; i < (int)(list.size()); i++) {
            uiOption(to_string(i + 5), list[i].getName());
        }

        uiPrompt();

        int choice;
        cin >> choice;

        if (choice == 1) {
            if (templateSearchPage(categories))
                return;
        }
        else if (choice == 2) {
            addCategoryPage(categories);
        }
        else if (choice == 3) {
            editCategoriesPage(categories);
        }
        else if (choice == 4) {
            return;
        }
        else if (choice >= 5 && choice - 5 < (int)(list.size())) {
            if (categoryPage(categories, list[choice - 5].getId()))
                return;
        }
    }
}

//-----------------------------------------------------------------------------------------