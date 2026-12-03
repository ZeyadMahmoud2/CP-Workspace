#pragma once
#include "../Common/Includes.h"
#include "Template.h"
#include "../Common/Utilities.h"

//Class category--------------------------------------------------------------------------------------------------------
class clsCategory {
private:
    int Id_;
    string Name_;
    vector<clsTemplate> Templates_;

public:
    clsCategory(int id, string name) {
        Id_ = id;
        Name_ = name;
    }


    clsCategory(int id, string name, vector<clsTemplate> templates) {
        Id_ = id;
        Name_ = name;
        Templates_ = templates;
    }

    int getId() { return Id_; }
    string getName() { return Name_; }

    vector<clsTemplate> getTemplates() {
        return Templates_;
    }

    void setName(string name) {
        Name_ = name;
    }

    void addTemplate(clsTemplate T) {
        Templates_.push_back(T);
    }

    clsTemplate* getTemplate(string fullName) {
        for (clsTemplate& T : Templates_) {
            if (T.getFullName() == fullName) {
                return &T;
            }
        }

        return nullptr;
    }

    bool removeTemplate(string fullName) {
        for (auto it = Templates_.begin(); it != Templates_.end(); it++) {
            if (it->getFullName() == fullName) {
                Templates_.erase(it);
                return true;
            }
        }

        return false;
    }
};
class clsCategories {
private:
    vector<clsCategory> Categories_;
    int NextCategoryId_ = 1;

public:
    clsCategories() {}

    clsCategories(int nextId, vector<clsCategory> categories) {
        NextCategoryId_ = nextId;
        Categories_ = categories;
    }
    bool categoryNameExists(string name) {
        for (clsCategory& C : Categories_) {
            if (normalizeText(C.getName()) == normalizeText(name)) {
                return true;
            }
        }

        return false;
    }

    int getNextCategoryId() {
        return NextCategoryId_;
    }

    vector<clsCategory> getCategories() {
        return Categories_;
    }

    clsCategory* getCategory(int id) {
        for (clsCategory& C : Categories_) {
            if (C.getId() == id) {
                return &C;
            }
        }

        return nullptr;
    }

    int addCategory(string name) {
        if (categoryNameExists(name)) {
            return -1;
        }

        clsCategory C(NextCategoryId_, name);
        Categories_.push_back(C);

        return NextCategoryId_++;
    }
    bool removeCategory(int id) {
        for (auto it = Categories_.begin(); it != Categories_.end(); it++) {
            if (it->getId() == id) {
                Categories_.erase(it);
                return true;
            }
        }
        return false;
    }
};
