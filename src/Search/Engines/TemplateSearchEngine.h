#pragma once
#include "../Indexes/IndexModels.h"

// template manager search engine -----------------------------------------------------------------
class clsTemplateSearchEngine {
private:
    clsCategoryTemplateIndex& Index_;
public:
    clsTemplateSearchEngine(clsCategoryTemplateIndex& index)
    : Index_(index) {}
    vector<clsTemplateMatch> search(string query) {
        vector<int> ids = Index_.search(query);
        vector<clsTemplateMatch> matches;
        for (int id : ids) {matches.push_back({id});}
        return matches;
    }
};
