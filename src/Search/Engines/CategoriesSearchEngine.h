#pragma once
#include "../Indexes/IndexManager.h"
#include "TemplateSearchEngine.h"
#include "../Types/IndexRecords.h"

class clsCategoriesSearchEngine {
private:
    clsIndexManager& IndexManager_;
public:
    clsCategoriesSearchEngine(clsIndexManager& indexManager)
        : IndexManager_(indexManager) {}
    vector<clsCategorySearchGroup> search(string query) {
        vector<int> matchedCategoryIDs =IndexManager_.getCategoriesIndex().search(query);
        vector<clsCategoryIndexEntry> categories =
            IndexManager_.getCategoriesIndex().getCategories();
        vector<clsCategorySearchGroup> results;
        for (clsCategoryIndexEntry C : categories) {
            clsCategorySearchGroup group;
            group.CategoryID = C.Id;
            group.CategoryNameMatched =find(matchedCategoryIDs.begin(),matchedCategoryIDs.end(),C.Id) != matchedCategoryIDs.end();
            clsCategoryTemplateIndex* index =IndexManager_.getCategoryTemplateIndex(C.Id);
            if (index != nullptr) {
                clsTemplateSearchEngine engine(*index);
                group.Templates = engine.search(query);
            }
            if (group.CategoryNameMatched || !group.Templates.empty()) {
                results.push_back(group);
            }
        }
        return results;
    }
};
