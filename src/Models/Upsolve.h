#pragma once
#include "../Common/Includes.h"

// Classes needtoupsole------------------------------------------------------------------------------------------
class clsUpsolveReference {
private:
    string Date_;
    int ProblemId_;
public:
    clsUpsolveReference(string date, int problemId) {
        Date_ = date;
        ProblemId_ = problemId;
    }
    string getDate() { return Date_; }
    int getProblemId() { return ProblemId_; }
};
class clsNeedToUpsolve {
private:
    vector<clsUpsolveReference> Problems_;
public:
    vector<clsUpsolveReference> getProblems() {
        return Problems_;
    }
    bool addProblem(string date, int problemId) {
        for (clsUpsolveReference& P : Problems_) {
            if (P.getDate() == date &&P.getProblemId() == problemId) return false;
        }
        clsUpsolveReference P(date, problemId);
        Problems_.push_back(P);
        return true;
    }
    bool removeProblem(string date, int problemId) {
        for (auto it = Problems_.begin(); it != Problems_.end(); it++) {
            if (it->getDate() == date &&it->getProblemId() == problemId) {
                Problems_.erase(it);
                return true;
                }
        }
        return false;
    }
};
