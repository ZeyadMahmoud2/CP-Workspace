#pragma once
#include "CategoriesSearchEngine.h"
#include "DailyTrackerSearchEngines.h"

class clsMainSearchEngine {
private:
    clsIndexManager& IndexManager_;

public:
    clsMainSearchEngine(clsIndexManager& indexManager): IndexManager_(indexManager) {}
    vector<clsCategorySearchGroup> searchTemplates(string query) {
        clsCategoriesSearchEngine engine(IndexManager_);
        return engine.search(query);
    }
    vector<clsDaySearchGroup> searchProblems(string query) {
        clsDaysSearchEngine engine(IndexManager_);
        return engine.search(query);
    }
};
