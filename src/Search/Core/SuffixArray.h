#pragma once
#include "../../Common/Includes.h"

class clsSuffixArray {
private:
    string Text_;
    vector<int> SuffixArray_;
    int compareSuffix(int position, const string& pattern) {
        for (int i = 0; i < (int)(pattern.size()); i++) {
            if (position + i >= (int)(Text_.size())) {
                return -1;
            }
            if (Text_[position + i] < pattern[i]) {
                return -1;
            }
            if (Text_[position + i] > pattern[i]) {
                return 1;
            }
        }

        return 0;
    }
    int lowerBound(const string& pattern) {
        int l = 0;
        int r = (int)(SuffixArray_.size());
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (compareSuffix(SuffixArray_[mid], pattern) < 0) {
                l = mid + 1;
            }
            else {
                r = mid;
            }
        }return l;}
    int upperBound(const string& pattern) {
        int l = 0;
        int r = (int)(SuffixArray_.size());
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (compareSuffix(SuffixArray_[mid], pattern) <= 0) {
                l = mid + 1;
            }
            else {
                r = mid;
            }
        }
        return l;
    }
public:
    void build(const string& text) {
        Text_ = text;

        string s = Text_ + '\0';

        int n = (int)(s.size());

        vector<int> p(n), c(n);
        vector<int> cnt(256, 0);

        for (int i = 0; i < n; i++) {
            cnt[(unsigned char)s[i]]++;
        }

        for (int i = 1; i < 256; i++) {
            cnt[i] += cnt[i - 1];
        }

        for (int i = n - 1; i >= 0; i--) {
            p[--cnt[(unsigned char)s[i]]] = i;
        }

        c[p[0]] = 0;
        int classes = 1;

        for (int i = 1; i < n; i++) {
            if (s[p[i]] != s[p[i - 1]]) {
                classes++;
            }

            c[p[i]] = classes - 1;
        }

        vector<int> pn(n), cn(n);
        for (int len = 1; len < n; len *= 2) {
            for (int i = 0; i < n; i++) {
                pn[i] = p[i] - len;

                if (pn[i] < 0) {
                    pn[i] += n;
                }
            }
            vector<int> count(classes, 0);
            for (int i = 0; i < n; i++) {
                count[c[pn[i]]]++;
            }
            for (int i = 1; i < classes; i++) {
                count[i] += count[i - 1];
            }
            for (int i = n - 1; i >= 0; i--) {
                p[--count[c[pn[i]]]] = pn[i];
            }
            cn[p[0]] = 0;
            int newClasses = 1;
            for (int i = 1; i < n; i++) {
                int cur1 = c[p[i]];
                int cur2 = c[(p[i] + len) % n];
                int prev1 = c[p[i - 1]];
                int prev2 = c[(p[i - 1] + len) % n];
                if (cur1 != prev1 || cur2 != prev2) {
                    newClasses++;
                }
                cn[p[i]] = newClasses - 1;
            }
            c.swap(cn);
            classes = newClasses;
        }
        SuffixArray_.clear();
        for (int i = 1; i < n; i++) {
            SuffixArray_.push_back(p[i]);
        }
    }
    vector<int> getSuffixArray() {
        return SuffixArray_;
    }
    vector<int> search(const string& pattern) {
        if (pattern.empty()) return {};
        int l = lowerBound(pattern);
        int r = upperBound(pattern);
        vector<int> positions;
        for (int i = l; i < r; i++) {
            positions.push_back(SuffixArray_[i]);
        }

        return positions;
    }
};
