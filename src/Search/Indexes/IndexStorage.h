#pragma once
#include "IndexModels.h"
#include "../../Common/FileSystemManager.h"
#include "../../Common/WorkspacePaths.h"

class clsIndexStorage {
public:
    static void saveCategoriesIndex(clsCategoriesIndex index) {
        stringstream data;
        vector<clsCategoryIndexEntry> categories =index.getCategories();
        for (clsCategoryIndexEntry C : categories) {
            data << C.Id << ' '
                 << quoted(C.Name) << '\n';
        }
        clsFileSystemManager::writeF(Tidx_dir() / "Categories.txt",data.str());
    }
    static clsCategoriesIndex loadCategoriesIndex() {
        string content = clsFileSystemManager::readF(
            Tidx_dir() / "Categories.txt"
        );
        stringstream data(content);
        clsCategoriesIndex index;
        int id;
        string name;
        while (data >> id >> quoted(name)) {
            index.addCategory(id, name);
        }
        index.build();
        return index;
    }
    static void saveCategoryTemplateIndex(clsCategoryTemplateIndex index) {
        stringstream data;

        vector<clsTemplate> templates = index.getTemplates();

        for (clsTemplate T : templates) {
            data << quoted(T.getName()) << ' '
                 << quoted(T.getExtension()) << '\n';
        }

        clsFileSystemManager::writeF(
            Tidx_dir() / (to_string(index.getCategoryID()) + ".txt"),
            data.str()
        );
    }
    static clsCategoryTemplateIndex loadCategoryTemplateIndex(int categoryId) {
        clsCategoryTemplateIndex index(categoryId);
        string content = clsFileSystemManager::readF(
            Tidx_dir() / (to_string(categoryId) + ".txt")
        );
        stringstream data(content);
        string name, extension;
        while (data >> quoted(name) >> quoted(extension)) {
            clsTemplate T(name, extension);
            index.addTemplate(T);
        }
        index.build();
        return index;
    }
    static void saveDayProblemsIndex(string date, clsDayProblemsIndex index) {
        stringstream data;
        vector<clsProblemIndexEntry> problems = index.getProblems();
        for (clsProblemIndexEntry P : problems) {
            data << P.Id << ' '
                 << quoted(P.Topic) << ' '
                 << quoted(P.Notes) << '\n';
        }
        clsFileSystemManager::writeF(
            Didx_dir() / (date + ".txt"),
            data.str()
        );
    }
    static clsDayProblemsIndex loadDayProblemsIndex(string date) {
        clsDayProblemsIndex index;
        string content = clsFileSystemManager::readF(
            Didx_dir() / (date + ".txt")
        );
        stringstream data(content);
        int id;
        string topic, notes;
        while (data >> id >> quoted(topic) >> quoted(notes)) {
            index.addProblem(id, topic, notes);
        }
        index.build();
        return index;
    }
    static void saveDaysIndex(clsDaysIndex index) {
        stringstream data;
        vector<string> dates = index.getDates();
        for (string date : dates) {
            data << quoted(date) << '\n';
        }
        clsFileSystemManager::writeF(
            Didx_dir() / "Days.txt",
            data.str()
        );
    }
    static clsDaysIndex loadDaysIndex() {
        clsDaysIndex index;
        string content = clsFileSystemManager::readF(
            Didx_dir() / "Days.txt"
        );
        stringstream data(content);
        string date;
        while (data >> quoted(date)) {
            index.addDay(date);
        }
        return index;
    }
};
