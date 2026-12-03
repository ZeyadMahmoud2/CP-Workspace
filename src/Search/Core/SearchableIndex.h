#pragma once
#include "Corpus.h"
#include "SuffixArray.h"

class clsSearchableIndex {
private:
    clsCorpus Corpus_;
    clsSuffixArray SuffixArray_;

public:
    void addSegment(string text, int recordId, string field = "") {
        Corpus_.addSegment(text, recordId, field);
    }
    void build() {
        SuffixArray_.build(Corpus_.getText());
    }
    vector<int> search(string pattern) {
        pattern = normalizeText(pattern);
        if (pattern.empty() || pattern.find('#') != string::npos) {
            return {};
        }
        vector<int> positions = SuffixArray_.search(pattern);
        vector<int> results;
        for (int position : positions) {
            clsRangeEntry* R = Corpus_.findRange(
                position, (int)(pattern.size())
            );
            if (R == nullptr) continue;
            if (find(results.begin(), results.end(), R->RecordID)
                == results.end()) {
                results.push_back(R->RecordID);
                }
        }
        return results;
    }
};
