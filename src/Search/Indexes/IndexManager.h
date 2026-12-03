#pragma once
#include "IndexBuilder.h"
#include "IndexStorage.h"
#include "../../Storage/DailyTrackerStorage.h"

class clsIndexManager {
private:
    clsCategoriesIndex CategoriesIndex_;
    vector<clsCategoryTemplateIndex> CategoryTemplateIndexes_;
    clsDaysIndex DaysIndex_;
    vector<pair<string, clsDayProblemsIndex>> DayProblemsIndexes_;
public:
    bool renameCategory(clsCategories& categories, int id, string newName) {
        if (!clsCategoriesStorage::renameCategory(categories, id, newName)) {
            return false;
        }
        rebuildCategoriesIndex();
        return true;
    }
    bool startDay() {
        if (!clsDailyTrackerStorage::startDay()) {
            return false;
        }
        addDay(getCurrentDate());
        return true;
    }
    bool deleteCategory(clsCategories& categories, int id) {
        if (!clsCategoriesStorage::deleteCategory(categories, id)) {
            return false;
        }
        removeCategoryTemplateIndex(id);
        return true;
    }
    bool addTemplate(clsCategory& category, clsTemplate T, string content) {
        if (!clsTemplateStorage::createTemplate(category.getName(), T, content)) {
            return false;}
        category.addTemplate(T);
        return rebuildCategoryTemplateIndex(category.getId());
    }
    bool importTemplate(clsCategory& category, fs::path source, clsTemplate T) {
        if (!clsTemplateStorage::copyTemplate(source, category.getName(), T)) {
            return false;
        }
        category.addTemplate(T);
        return rebuildCategoryTemplateIndex(category.getId());
    }
    bool renameTemplate(clsCategory& category, clsTemplate& T, string newName) {
        if (!clsTemplateStorage::renameTemplate(category.getName(), T, newName)) {
            return false;
        }
        return rebuildCategoryTemplateIndex(category.getId());
    }
    bool deleteTemplate(clsCategory& category, clsTemplate T) {
        clsTemplateStorage::deleteTemplate(category.getName(), T);
        category.removeTemplate(T.getFullName());
        return rebuildCategoryTemplateIndex(category.getId());
    }
    int addProblem(clsDay& day, string link, int state,int time, string topic, string notes) {
        int id = clsDailyTrackerStorage::addProblem(day, link, state, time, topic, notes);
        rebuildDayProblemsIndex(day.getDate());
        return id;
    }
    bool editProblemTopic(clsDay& day, int problemId, string topic) {
        if (!clsDailyTrackerStorage::editProblemTopic(day, problemId, topic)) {return false;}
        return rebuildDayProblemsIndex(day.getDate());
    }
    bool editProblemNotes(clsDay& day, int problemId, string notes) {
        if (!clsDailyTrackerStorage::editProblemNotes(day, problemId, notes)) {
            return false;
        }
        return rebuildDayProblemsIndex(day.getDate());
    }
    bool editProblemTime(clsDay& day, int problemId, int time) {
        return clsDailyTrackerStorage::editProblemTime(day, problemId, time);
    }
    bool removeProblem(clsDay& day, clsNeedToUpsolve& upsolve, int problemId) {
        if (!clsDailyTrackerStorage::removeProblem(day, upsolve, problemId)) {
            return false;
        }
        return rebuildDayProblemsIndex(day.getDate());
    }
    bool removeFromNeedToUpsolve(clsNeedToUpsolve& upsolve,string date,int problemId) {
        return clsDailyTrackerStorage::removeFromNeedToUpsolve(
            upsolve, date, problemId
        );
    }
    int addUpsolveProblem(clsDay& day,clsNeedToUpsolve& upsolve,string link) {
        return clsDailyTrackerStorage::addUpsolveProblem(day, upsolve, link);
    }
    void rebuildCategoriesIndex() {
        CategoriesIndex_ = clsIndexBuilder::buildCategoriesIndex();
        clsIndexStorage::saveCategoriesIndex(CategoriesIndex_);
    }
    bool rebuildCategoryTemplateIndex(int categoryId) {
        clsCategories categories = clsCategoriesStorage::loadCategories();
        clsCategory* C = categories.getCategory(categoryId);
        if (C == nullptr) return false;
        clsCategoryTemplateIndex index =
            clsIndexBuilder::buildCategoryTemplateIndex(*C);
        bool found = false;
        for (clsCategoryTemplateIndex& current : CategoryTemplateIndexes_) {
            if (current.getCategoryID() == categoryId) {
                current = index;
                found = true;
                break;
            }
        }
        if (!found) {
            CategoryTemplateIndexes_.push_back(index);
        }
        clsIndexStorage::saveCategoryTemplateIndex(index);
        return true;
    }
    bool rebuildDayProblemsIndex(string date) {
        clsDayProblemsIndex index =clsIndexBuilder::buildDayProblemsIndex(date);
        bool found = false;
        for (auto& entry : DayProblemsIndexes_) {
            if (entry.first == date) {
                entry.second = index;
                found = true;
                break;
            }
        }
        if (!found) {
            DayProblemsIndexes_.push_back({date, index});
        }
        clsIndexStorage::saveDayProblemsIndex(date, index);
        return true;
    }
    void rebuildDaysIndex() {
        DaysIndex_ = clsIndexBuilder::buildDaysIndex();
        clsIndexStorage::saveDaysIndex(DaysIndex_);
    }
    void removeCategoryTemplateIndex(int categoryId) {
        for (auto it = CategoryTemplateIndexes_.begin();
             it != CategoryTemplateIndexes_.end(); it++) {

            if (it->getCategoryID() == categoryId) {
                CategoryTemplateIndexes_.erase(it);
                break;
            }
             }
        clsFileSystemManager::deleteF(
            Tidx_dir() / (to_string(categoryId) + ".txt")
        );
        rebuildCategoriesIndex();
    }
    clsCategoriesIndex& getCategoriesIndex() {
        return CategoriesIndex_;
    }
    clsDaysIndex& getDaysIndex() {
        return DaysIndex_;
    }
    clsCategoryTemplateIndex* getCategoryTemplateIndex(int categoryId) {
        for (clsCategoryTemplateIndex& index : CategoryTemplateIndexes_) {
            if (index.getCategoryID() == categoryId) {
                return &index;
            }
        }
        return nullptr;
    }
    clsDayProblemsIndex* getDayProblemsIndex(string date) {
        for (auto& entry : DayProblemsIndexes_) {
            if (entry.first == date) {
                return &entry.second;
            }
        }
        return nullptr;
    }
    void loadIndexes(){
        CategoryTemplateIndexes_.clear();
        DayProblemsIndexes_.clear();
        fs::path categoriesPath = Tidx_dir() / "Categories.txt";
        if (fs::exists(categoriesPath) && fs::file_size(categoriesPath) > 0) {
            CategoriesIndex_ = clsIndexStorage::loadCategoriesIndex();
        }
        else {
            CategoriesIndex_ = clsIndexBuilder::buildCategoriesIndex();
            clsIndexStorage::saveCategoriesIndex(CategoriesIndex_);
        }
        fs::path daysPath = Didx_dir() / "Days.txt";
        if (fs::exists(daysPath) && fs::file_size(daysPath) > 0) {
            DaysIndex_ = clsIndexStorage::loadDaysIndex();
        }
        else {
            DaysIndex_ = clsIndexBuilder::buildDaysIndex();
            clsIndexStorage::saveDaysIndex(DaysIndex_);
        }
        clsCategories categories = clsCategoriesStorage::loadCategories();
        for (clsCategory C : categories.getCategories()) {
            fs::path indexPath = Tidx_dir() / (to_string(C.getId()) + ".txt");
            clsCategoryTemplateIndex index(C.getId());
            if (fs::exists(indexPath) && fs::file_size(indexPath) > 0) {
                index = clsIndexStorage::loadCategoryTemplateIndex(C.getId());
            }
            else {
                index = clsIndexBuilder::buildCategoryTemplateIndex(C);
                clsIndexStorage::saveCategoryTemplateIndex(index);
            }
            CategoryTemplateIndexes_.push_back(index);
        }
        for (string date : DaysIndex_.getDates()) {
            fs::path indexPath = Didx_dir() / (date + ".txt");
            clsDayProblemsIndex index;
            if (fs::exists(indexPath) && fs::file_size(indexPath) > 0) {
                index = clsIndexStorage::loadDayProblemsIndex(date);
            }
            else {
                index = clsIndexBuilder::buildDayProblemsIndex(date);
                clsIndexStorage::saveDayProblemsIndex(date, index);
            }
            DayProblemsIndexes_.push_back({date, index});
        }
    }
    void addDay(string date) {
        rebuildDaysIndex();
        rebuildDayProblemsIndex(date);
    }
    void editTemplate(clsCategory& category, clsTemplate T, string content) {
        clsTemplateStorage::editTemplate(category.getName(), T, content);
    }
    void addCategory(int categoryId) {
        rebuildCategoriesIndex();
        rebuildCategoryTemplateIndex(categoryId);
    }
};
extern clsIndexManager IndexManager;
