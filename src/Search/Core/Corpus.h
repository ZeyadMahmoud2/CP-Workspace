#pragma once
#include "../../Common/Includes.h"

// help classes for Search Engine-----------------------------------------------------------------------------------------------
struct clsRangeEntry {
    int Start;
    int Length;
    int RecordID;
    string Field;
};
class clsCorpus {
private:
    string Text_;
    vector<clsRangeEntry> Ranges_;
public:
    void addSegment(string text, int recordId, string field = "") {
        text = normalizeText(text);
        if (text.empty() || text.find('#') != string::npos) {
            return;
        }
        clsRangeEntry R;
        R.Start = (int)(Text_.size());
        R.Length = (int)(text.size());
        R.RecordID = recordId;
        R.Field = field;
        Ranges_.push_back(R);
        Text_ += text + '#';
    }
    string getText() {
        return Text_;
    }
    vector<clsRangeEntry> getRanges() {
        return Ranges_;
    }
    clsRangeEntry* findRange(int position, int queryLength) {
        int l = 0;
        int r = (int)(Ranges_.size());
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (Ranges_[mid].Start <= position) {
                l = mid + 1;
            }
            else {
                r = mid;
            }
        }
        if (l == 0) return nullptr;
        clsRangeEntry& R = Ranges_[l - 1];
        if (position + queryLength > R.Start + R.Length) {
            return nullptr;
        }
        return &R;
    }
};
