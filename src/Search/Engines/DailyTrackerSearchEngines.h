#pragma once
#include "../Indexes/IndexManager.h"
#include "../Types/IndexRecords.h"

// Daily Tracker Search Engines----------------------
class clsDaySearchEngine {
private:
    clsDayProblemsIndex& Index_;
public:
    clsDaySearchEngine(clsDayProblemsIndex& index)
        : Index_(index) {}
    vector<clsProblemMatch> search(string query) {
        vector<int> ids = Index_.search(query);
        vector<clsProblemMatch> matches;
        for (int id : ids) {
            matches.push_back({id});
        }
        return matches;
    }
};
class clsDaysSearchEngine {
private:
    clsIndexManager& IndexManager_;
public:
    clsDaysSearchEngine(clsIndexManager& indexManager)
        : IndexManager_(indexManager) {}
    vector<clsDaySearchGroup> search(string query) {
        vector<clsDaySearchGroup> results;
        vector<string> dates =
            IndexManager_.getDaysIndex().getDates();
        for (string date : dates) {
            clsDayProblemsIndex* index =IndexManager_.getDayProblemsIndex(date);
            if (index == nullptr) continue;
            clsDaySearchEngine engine(*index);
            vector<clsProblemMatch> matches =engine.search(query);
            if (matches.empty()) continue;
            clsDaySearchGroup group;
            group.Date = date;
            group.Problems = matches;
            results.push_back(group);
        }
        return results;
    }
};
