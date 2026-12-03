#pragma once
#include "../Common/FileSystemManager.h"
#include "../Common/WorkspacePaths.h"
#include "../Models/Template.h"

class clsTemplateStorage {
public:
    static bool templateNameExists(string categoryName, string name) {
        fs::path categoryPath = T_dir() / categoryName;

        if (!fs::exists(categoryPath)) return false;

        for (auto& entry : fs::directory_iterator(categoryPath)) {
            if (entry.is_regular_file() &&
                normalizeText(entry.path().stem().string()) == normalizeText(name)) {
                return true;
                }
        }

        return false;
    }
    static fs::path getTemplatePath(string categoryName, clsTemplate T) {
        return T_dir() / categoryName / T.getFullName();
    }

    static vector<clsTemplate> loadTemplates(string categoryName) {
        vector<clsTemplate> templates;

        fs::path categoryPath = T_dir() / categoryName;

        for (auto& entry : fs::directory_iterator(categoryPath)) {
            if (entry.is_regular_file()) {
                string name = entry.path().stem().string();
                string extension = entry.path().extension().string();

                clsTemplate T(name, extension);
                templates.push_back(T);
            }
        }

        return templates;
    }

    static bool createTemplate(string categoryName, clsTemplate T, string content) {
        if (templateNameExists(categoryName, T.getName())) {
            return false;
        }

        clsFileSystemManager::createD(T_dir() / categoryName);

        clsFileSystemManager::writeF(
            getTemplatePath(categoryName, T),
            content
        );

        return true;
    }
    static bool copyTemplate(fs::path source, string categoryName, clsTemplate T) {
        error_code error;

        if (!fs::is_regular_file(source, error) || error) {
            return false;
        }

        if (templateNameExists(categoryName, T.getName())) {
            return false;
        }

        fs::create_directories(T_dir() / categoryName, error);

        if (error) {
            return false;
        }

        return clsFileSystemManager::copyF(
            source,
            getTemplatePath(categoryName, T)
        );
    }
    static string readTemplate(string categoryName, clsTemplate T) {
        return clsFileSystemManager::readF(
            getTemplatePath(categoryName, T)
        );
    }

    static void editTemplate(string categoryName, clsTemplate T, string content) {
        clsFileSystemManager::writeF(
            getTemplatePath(categoryName, T),
            content
        );
    }
    static bool renameTemplate(string categoryName, clsTemplate& T, string newName) {
        if (normalizeText(T.getName()) == normalizeText(newName)) {
            return true;
        }

        if (templateNameExists(categoryName, newName)) {
            return false;
        }

        fs::path newPath = T_dir() / categoryName /
                           (newName + T.getExtension());

        clsFileSystemManager::renameP(
            getTemplatePath(categoryName, T),
            newPath
        );

        T.setName(newName);

        return true;
    }
    static void deleteTemplate(string categoryName, clsTemplate T) {
        clsFileSystemManager::deleteF(
            getTemplatePath(categoryName, T)
        );
    }
};
