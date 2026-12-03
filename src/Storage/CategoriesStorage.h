#pragma once
#include "../Common/FileSystemManager.h"
#include "../Common/WorkspacePaths.h"
#include "../Models/Category.h"
#include "TemplateStorage.h"

class clsCategoriesStorage {
public:
    static void saveCategories(clsCategories categories) {
        stringstream data;

        data << categories.getNextCategoryId() << '\n';

        vector<clsCategory> list = categories.getCategories();

        for (clsCategory C : list) {
            data << C.getId() << ' '
                 << quoted(C.getName()) << '\n';
        }

        clsFileSystemManager::writeF(
            categories_data(),
            data.str()
        );
    }
    static clsCategories loadCategories() {
        string content = clsFileSystemManager::readF(categories_data());

        stringstream data(content);

        int nextId = 1;
        data >> nextId;

        vector<clsCategory> categories;

        int id;
        string name;

        while (data >> id >> quoted(name)) {
            vector<clsTemplate> templates;

            fs::path categoryPath = T_dir() / name;

            if (fs::exists(categoryPath)) {
                templates = clsTemplateStorage::loadTemplates(name);
            }

            clsCategory C(id, name, templates);
            categories.push_back(C);
        }

        return clsCategories(nextId, categories);
    }
    static int addCategory(clsCategories& categories, string name) {
        int id = categories.addCategory(name);

        if (id == -1) {
            return -1;
        }

        clsFileSystemManager::createD(T_dir() / name);

        saveCategories(categories);

        return id;
    }
    static bool renameCategory(clsCategories& categories, int id, string newName) {
        clsCategory* C = categories.getCategory(id);

        if (C == nullptr) return false;

        if (normalizeText(C->getName()) == normalizeText(newName)) {
            return true;
        }

        if (categories.categoryNameExists(newName)) {
            return false;
        }

        string oldName = C->getName();

        fs::path oldPath = T_dir() / oldName;
        fs::path newPath = T_dir() / newName;

        if (fs::exists(oldPath)) {
            clsFileSystemManager::renameP(oldPath, newPath);
        }

        C->setName(newName);

        saveCategories(categories);

        return true;
    }
    static bool deleteCategory(clsCategories& categories, int id) {
        clsCategory* C = categories.getCategory(id);

        if (C == nullptr) return false;

        string name = C->getName();

        fs::path categoryPath = T_dir() / name;

        if (fs::exists(categoryPath)) {
            clsFileSystemManager::deleteD(categoryPath);
        }

        categories.removeCategory(id);

        saveCategories(categories);

        return true;
    }
};
