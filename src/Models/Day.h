#pragma once
#include "Problem.h"
#include "../Common/Utilities.h"

// Classes Day---------------------------------------------------------------------------------------
class clsDay {
private:
    string Date_;
    vector<clsProblem> Problems_;
    int NextProblemId_ = 1;
public:
    clsDay() {
        Date_ = getCurrentDate();
    }
    clsDay(string date) {
        Date_ = date;
    }
    clsDay(string date, int nextId, vector<clsProblem> problems) {
        Date_ = date;
        NextProblemId_ = nextId;
        Problems_ = problems;
    }
    string getDate() { return Date_; }
    int getNextProblemId() { return NextProblemId_; }
    int getProblemsCount() { return Problems_.size(); }
    vector<clsProblem> getProblems() {return Problems_;}
    clsProblem* getProblem(int id) {
        for (clsProblem& P : Problems_) {
            if (P.getId() == id) {
                return &P;
            }
        }
        return nullptr;
    }
    int getTotalMinutes() {
        int total = 0;
        for (clsProblem& P : Problems_) {
            total += P.getTime();
        }
        return total;
    }
    int addProblem(string link, int state) {
        clsProblem P(NextProblemId_, link, state);
        Problems_.push_back(P);
        return NextProblemId_++;
    }
    int addProblem(string link, int state, int time,string topic, string notes) {
        clsProblem P(NextProblemId_, link, state, time, topic, notes);
        Problems_.push_back(P);
        return NextProblemId_++;
    }
    bool removeProblem(int id) {
        for (auto it = Problems_.begin(); it != Problems_.end(); it++) {
            if (it->getId() == id) {
                Problems_.erase(it);
                return true;
            }
        }
        return false;
    }

    bool editProblemTime(int id, int time) {
        clsProblem* P = getProblem(id);
        if (P == nullptr) return false;
        P->setTime(time);
        return true;
    }
    bool editProblemTopic(int id, string topic) {
        clsProblem* P = getProblem(id);
        if (P == nullptr) return false;
        P->setTopic(topic);
        return true;
    }
    bool editProblemNotes(int id, string notes) {
        clsProblem* P = getProblem(id);
        if (P == nullptr) return false;
        P->setNotes(notes);
        return true;
    }
};
