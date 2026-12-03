#include "Pages.h"

// template pages -------------------

bool displayTemplatePage(string categoryName, clsTemplate T);
bool categoryPage(clsCategories& categories, int categoryId);
bool templateSearchPage(clsCategories& categories) {
    clsCategoriesSearchEngine engine(IndexManager);
    while (true) {
        clearScreen();
        cout << "================================\n";
        cout << "          GLOBAL SEARCH\n";
        cout << "================================\n\n";
        string query;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Search Query: ";
        getline(cin, query);
        vector<clsCategorySearchGroup> results = engine.search(query);
        cout << "\n================================\n";
        cout << "          SEARCH RESULTS\n";
        cout << "================================\n\n";
        for (int i = 0; i < (int)(results.size()); i++) {
            clsCategory* category =categories.getCategory(results[i].CategoryID);
            cout << i + 1 << ". " << category->getName() << '\n';
            clsCategoryTemplateIndex* index =
                IndexManager.getCategoryTemplateIndex(results[i].CategoryID);
            for (int j = 0; j < (int)(results[i].Templates.size()); j++) {
                clsTemplate* T = index->getTemplate(
                    results[i].Templates[j].TemplateIndex
                );
                cout << "   " << i + 1 << "." << j + 1<< " " << T->getFullName() << '\n';
            }
            cout << '\n';
        }
        int searchAgain = (int)(results.size()) + 1;
        int returnPrevious = (int)(results.size()) + 2;
        cout << searchAgain << ". Search Again\n";
        cout << returnPrevious << ". Return to Previous\n\n";
        cout << "Choose an option: ";
        string choice;
        cin >> choice;
        if (choice == to_string(searchAgain)) continue;
        if (choice == to_string(returnPrevious)) return false;
        size_t dot = choice.find('.');
        int categoryChoice = stoi(choice.substr(0, dot));
        if (categoryChoice < 1 ||categoryChoice > (int)(results.size())) {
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
        clsCategoryTemplateIndex* index =IndexManager.getCategoryTemplateIndex(group.CategoryID);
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
    cout << "================================\n";
    cout << "          ADD CATEGORY\n";
    cout << "================================\n\n";
    string name;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Category Name: ";
    getline(cin, name);
    int id = clsCategoriesStorage::addCategory(categories, name);
    if (id == -1) {
        cout << "\nCategory already exists.\n";
        return;
    }
    IndexManager.addCategory(id);
    cout << "\nCategory added successfully.\n";
}
void editCategoriesPage(clsCategories& categories) {
    while (true) {
        clearScreen();
        cout << "================================\n";
        cout << "          EDIT CATEGORY\n";
        cout << "================================\n\n";
        cout << "1. Rename Category\n";
        cout << "2. Delete Category\n";
        cout << "3. Return to Previous\n\n";
        vector<clsCategory> list = categories.getCategories();
        cout << "--------------------------------\n";
        cout << "          CATEGORIES\n";
        cout << "--------------------------------\n\n";
        for (int i = 0; i < (int)(list.size()); i++) {
            cout << i + 4 << ". "<< list[i].getName() << '\n';
        }
        cout << "\n--------------------------------\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 3) {
            return;
        }
        if (choice != 1 && choice != 2) {
            continue;
        }
        if (list.empty()) {
            cout << "\nNo categories available.\n";
            continue;
        }
        cout << "Choose a Category: ";
        int categoryChoice;
        cin >> categoryChoice;
        if (categoryChoice < 4 ||categoryChoice - 4 >= (int)(list.size())) {
            continue;
        }
        int categoryId = list[categoryChoice - 4].getId();
        if (choice == 1) {
            string newName;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter New Category Name: ";
            getline(cin, newName);
            if (IndexManager.renameCategory(categories, categoryId, newName)) {
                cout << "\nCategory renamed successfully.\n";
            }else {
                cout << "\nCategory name already exists.\n";}
        }
        else {if (IndexManager.deleteCategory(categories, categoryId)) {cout << "\nCategory deleted successfully.\n";}}
    }
}
bool categorySearchPage(int categoryId, string categoryName) {
    clsCategoryTemplateIndex* index =IndexManager.getCategoryTemplateIndex(categoryId);
    if (index == nullptr) return false;
    clsTemplateSearchEngine engine(*index);
    while (true) {
        clearScreen();
        cout << "================================\n";
        cout << "          CATEGORY SEARCH\n";
        cout << "================================\n\n";
        string query;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Search Query: ";
        getline(cin, query);
        vector<clsTemplateMatch> matches = engine.search(query);
        cout << "\n================================\n";
        cout << "          SEARCH RESULTS\n";
        cout << "================================\n\n";
        if (matches.empty()) {
            cout << "No matching templates found.\n\n";
        }
        for (int i = 0; i < (int)(matches.size()); i++) {
            clsTemplate* T = index->getTemplate(matches[i].TemplateIndex);
            cout << i + 1 << ". " << T->getFullName() << '\n';
        }
        int searchAgain = (int)(matches.size()) + 1;
        int returnPrevious = (int)(matches.size()) + 2;

        cout << "\n" << searchAgain << ". Search Again\n";
        cout << returnPrevious << ". Return to Previous\n\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == searchAgain) continue;
        if (choice == returnPrevious) return false;
        if (choice < 1 || choice > (int)(matches.size())) {
            continue;
        }
        clsTemplate* T =index->getTemplate(matches[choice - 1].TemplateIndex);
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
        cout << "================================\n";
        cout << "          ADD TEMPLATE\n";
        cout << "================================\n\n";
        cout << "1. New\n";
        cout << "2. Add File\n";
        cout << "3. Return to Previous\n\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 3) {
            return;
        }
        if (choice == 1) {
            string fileName;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nEnter File Name: ";
            getline(cin, fileName);
            fs::path path(fileName);
            clsTemplate T(path.stem().string(),path.extension().string());
            cout << "\nEnter Template Content:\n";
            cout << "Type 00 on a separate line to finish.\n\n";
            string content = readMultiLineContent();
            if (IndexManager.addTemplate(*category, T, content)) {
                cout << "\nTemplate created successfully.\n";
            }
            else {
                cout << "\nA Template with this name already exists.\n";
            }
        }
        else if (choice == 2) {
            while (true) {
                string sourcePath, name, extension;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nEnter Original File Path: ";
                getline(cin, sourcePath);
                cout << "Enter File Name: ";
                getline(cin, name);
                cout << "Enter File Extension: ";
                getline(cin, extension);
                if (!fs::exists(sourcePath) || !fs::is_regular_file(sourcePath)) {
                    cout << "\nInvalid File Path. Please try again.\n";
                    continue;
                }
                clsTemplate T(name, extension);
                if (IndexManager.importTemplate(*category, fs::path(sourcePath), T)) {
                    cout << "\nTemplate imported successfully.\n";
                }
                else {
                    cout << "\nA Template with this name already exists.\n";
                }
                break;
            }
        }
    }
}
void editTemplatePage(clsCategories& categories, int categoryId) {
    clsCategory* category = categories.getCategory(categoryId);
    if (category == nullptr) return;
    while (true) {
        clearScreen();
        cout << "================================\n";
        cout << "          EDIT TEMPLATE\n";
        cout << "================================\n\n";
        cout << "1. Rename Template\n";
        cout << "2. Remove Template\n";
        cout << "3. Edit\n";
        cout << "4. Return to Previous\n\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 4) return;
        if (choice < 1 || choice > 3) continue;
        vector<clsTemplate> templates = category->getTemplates();
        if (templates.empty()) {
            cout << "\nNo Templates available.\n";
            continue;
        }
        cout << "\n--------------------------------\n";
        cout << "            TEMPLATES\n";
        cout << "--------------------------------\n\n";
        for (int i = 0; i < (int)(templates.size()); i++) {
            cout << i + 1 << ". "<< templates[i].getFullName() << '\n';
        }
        cout << "\nChoose a Template: ";
        int templateChoice;
        cin >> templateChoice;
        if (templateChoice < 1 ||
            templateChoice > (int)(templates.size())) {
            continue;
        }
        clsTemplate* T = category->getTemplate(templates[templateChoice - 1].getFullName());
        if (choice == 1) {
            string newName;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter New Template Name: ";
            getline(cin, newName);
            if (IndexManager.renameTemplate(*category, *T, newName)) {
                cout << "\nTemplate renamed successfully.\n";
            }
            else {
                cout << "\nA Template with this name already exists.\n";
            }
        }
        else if (choice == 2) {
            IndexManager.deleteTemplate(*category, *T);
            cout << "\nTemplate deleted successfully.\n";}
        else if (choice == 3) {
            cout << "\n================================\n";
            cout << "       CURRENT CONTENT\n";
            cout << "================================\n\n";
            cout << clsTemplateStorage::readTemplate(category->getName(), *T);
            cout << "\n================================\n";
            cout << "         NEW CONTENT\n";
            cout << "================================\n\n";
            cout << "Type 00 on a separate line to finish.\n\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string content = readMultiLineContent();
            IndexManager.editTemplate(*category, *T, content);
            cout << "\nTemplate updated successfully.\n";
        }
    }
}
bool displayTemplatePage(string categoryName, clsTemplate T) {
    while (true) {
        clearScreen();
        cout << "================================\n";
        cout << "         DISPLAY TEMPLATE\n";
        cout << "================================\n\n";
        cout << "Template: " << T.getFullName() << "\n\n";
        cout << clsTemplateStorage::readTemplate(categoryName, T);
        cout << "\n\n--------------------------------\n";
        cout << "1. Return to Previous Page\n";
        cout << "2. Return to Main Menu\n\n";
        cout << "Choose an option: ";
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
        if (category == nullptr) return false ;
        cout << "================================\n";
        cout << "          " << category->getName() << '\n';
        cout << "================================\n\n";
        cout << "1. Search\n";
        cout << "2. Add Template\n";
        cout << "3. Edit Template\n";
        cout << "4. Return to Main Menu\n\n";
        cout << "--------------------------------\n";
        cout << "            TEMPLATES\n";
        cout << "--------------------------------\n\n";
        vector<clsTemplate> templates = category->getTemplates();
        for (int i = 0; i < (int)(templates.size()); i++) {
            cout << i + 5 << ". "<< templates[i].getFullName() << '\n';
        }
        cout << "\n--------------------------------\n";
        cout << "Choose an option: ";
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
            return true ;
        }
        else if (choice >= 5 &&choice - 5 < (int)(templates.size())) {
            if (displayTemplatePage(category->getName(), templates[choice - 5]))
                return true;
        }
    }
}
void templateManagerPage() {
    clsCategories categories =clsCategoriesStorage::loadCategories();
    while (true) {
        clearScreen();
        cout << "================================\n";
        cout << "        TEMPLATE MANAGER\n";
        cout << "================================\n\n";
        cout << "1. Search\n";
        cout << "2. Add Category\n";
        cout << "3. Edit Category\n";
        cout << "4. Return to Main Menu\n\n";
        cout << "--------------------------------\n";
        cout << "          CATEGORIES\n";
        cout << "--------------------------------\n\n";
        vector<clsCategory> list = categories.getCategories();
        for (int i = 0; i < (int)(list.size()); i++) {
            cout << i + 5 << ". " << list[i].getName() << '\n';
        }
        cout << "\n--------------------------------\n";
        cout << "Choose an option: ";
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
