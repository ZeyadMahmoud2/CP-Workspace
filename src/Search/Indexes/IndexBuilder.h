#pragma once
#include "IndexModels.h"
#include "../../Storage/CategoriesStorage.h"
#include "../../Storage/DayStorage.h"

class clsIndexBuilder {
public:
    static clsCategoriesIndex buildCategoriesIndex() {
        clsCategories categories =
            clsCategoriesStorage::loadCategories();
        clsCategoriesIndex index;
        vector<clsCategory> list = categories.getCategories();
        for (clsCategory C : list) {
            index.addCategory(C.getId(), C.getName());
        }
        index.build();
        return index;
    }
    static clsCategoryTemplateIndex buildCategoryTemplateIndex(clsCategory category) {
        clsCategoryTemplateIndex index(category.getId());

        vector<clsTemplate> templates = category.getTemplates();

        for (clsTemplate T : templates) {
            index.addTemplate(T);
        }

        index.build();

        return index;
    }
    static clsDayProblemsIndex buildDayProblemsIndex(string date) {
        clsDay day = clsDayStorage::loadDay(date);
        clsDayProblemsIndex index;
        vector<clsProblem> problems = day.getProblems();
        for (clsProblem P : problems) {
            if (P.getState() == "Upsolve") continue;
            index.addProblem(
                P.getId(),
                P.getTopic(),
                P.getNotes()
            );
        }
        index.build();

        return index;
    }
    static clsDaysIndex buildDaysIndex() {
        clsDaysIndex index;
        vector<string> dates;
        for (auto& entry : fs::directory_iterator(DT_dir())) {
            if (entry.is_directory() &&
                fs::exists(entry.path() / "Day.txt")) {
                dates.push_back(entry.path().filename().string());
                }
        }
        sort(dates.begin(), dates.end(),
             [](const string& a, const string& b) {
                 string dateA = a.substr(6, 4) + a.substr(3, 2) + a.substr(0, 2);
                 string dateB = b.substr(6, 4) + b.substr(3, 2) + b.substr(0, 2);
                 return dateA > dateB;
             });
        for (string date : dates) {
            index.addDay(date);
        }
        return index;
    }
};
