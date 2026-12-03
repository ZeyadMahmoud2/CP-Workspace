#pragma once
#include "../../Common/Includes.h"
#include "../../Models/Template.h"
#include "../Types/IndexRecords.h"
#include "../Core/SearchableIndex.h"

// index managment------------------------------------------------------------------------------------------------------
class clsCategoriesIndex{
private:
    vector<clsCategoryIndexEntry> Categories_;
    clsSearchableIndex SearchableIndex_;
public:
    void addCategory(int id, string name) {
        Categories_.push_back({id, name});
        SearchableIndex_.addSegment(name, id);
    }
    void build() {SearchableIndex_.build();}
    vector<int> search(string pattern) {return SearchableIndex_.search(pattern);}
    vector<clsCategoryIndexEntry> getCategories() {return Categories_;}
};
class clsCategoryTemplateIndex {
private:
    int CategoryID_;
    vector<clsTemplate> Templates_;
    clsSearchableIndex SearchableIndex_;

public:
    clsCategoryTemplateIndex(int categoryId) {
        CategoryID_ = categoryId;
    }
    void addTemplate(clsTemplate T) {
        int id = (int)(Templates_.size());

        Templates_.push_back(T);

        SearchableIndex_.addSegment(
            T.getFullName(), id
        );
    }
    void build() {
        SearchableIndex_.build();
    }
    vector<int> search(string pattern) {
        return SearchableIndex_.search(pattern);
    }
    int getCategoryID() {
        return CategoryID_;
    }
    clsTemplate* getTemplate(int id) {
        if (id < 0 || id >= (int)(Templates_.size())) {
            return nullptr;
        }
        return &Templates_[id];
    }
    vector<clsTemplate> getTemplates() {
        return Templates_;
    }
};
class clsDaysIndex {
private:
    vector<string> Dates_;
public:
    void addDay(string date) {
        Dates_.push_back(date);
    }
    bool removeDay(string date) {
        for (auto it = Dates_.begin(); it != Dates_.end(); it++) {
            if (*it == date) {
                Dates_.erase(it);
                return true;
            }
        }

        return false;
    }
    vector<string> getDates() {
        return Dates_;
    }
    int getDaysCount() {
        return (int)(Dates_.size());
    }
};
class clsDayProblemsIndex {
private:
    vector<clsProblemIndexEntry> Problems_;
    clsSearchableIndex SearchableIndex_;

public:
    void addProblem(int problemId, string topic, string notes) {
        Problems_.push_back({problemId, topic, notes});

        SearchableIndex_.addSegment(topic, problemId, "TOPIC");
        SearchableIndex_.addSegment(notes, problemId, "NOTES");
    }
    void build() {
        SearchableIndex_.build();
    }
    vector<int> search(string pattern) {
        return SearchableIndex_.search(pattern);
    }
    vector<clsProblemIndexEntry> getProblems() {
        return Problems_;
    }
};
