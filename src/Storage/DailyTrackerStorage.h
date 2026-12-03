#pragma once
#include "DayStorage.h"
#include "NeedToUpsolveStorage.h"

// class Daily Tracker storage---------------------------------------------------------------------------------
class clsDailyTrackerStorage {
public:
    static bool startDay() {
        return clsDayStorage::createDay();
    }
    static int addProblem(clsDay& day, string link, int state,
                      int time, string topic, string notes) {
        int id = day.addProblem(link, state, time, topic, notes);
        clsDayStorage::saveDay(day);
        return id;
    }
    static bool removeFromNeedToUpsolve(clsNeedToUpsolve& upsolve,string date,int problemId) {
        if (!upsolve.removeProblem(date, problemId)) {
            return false;
        }

        clsNeedToUpsolveStorage::saveNeedToUpsolve(upsolve);

        return true;
    }
    static int addUpsolveProblem(clsDay& day,clsNeedToUpsolve& upsolve,string link) {
        int id = day.addProblem(link, 3);
        upsolve.addProblem(day.getDate(), id);
        clsDayStorage::saveDay(day);
        clsNeedToUpsolveStorage::saveNeedToUpsolve(upsolve);

        return id;
    }
    static bool editProblemTime(clsDay& day, int problemId, int time) {
        if (!day.editProblemTime(problemId, time)) {
            return false;
        }

        clsDayStorage::saveDay(day);
        return true;
    }

    static bool editProblemTopic(clsDay& day, int problemId, string topic) {
        if (!day.editProblemTopic(problemId, topic)) {
            return false;
        }

        clsDayStorage::saveDay(day);
        return true;
    }

    static bool editProblemNotes(clsDay& day, int problemId, string notes) {
        if (!day.editProblemNotes(problemId, notes)) {
            return false;
        }

        clsDayStorage::saveDay(day);
        return true;
    }
    static bool removeProblem(clsDay& day, clsNeedToUpsolve& upsolve, int problemId) {
        if (!day.removeProblem(problemId)) {
            return false;
        }

        upsolve.removeProblem(day.getDate(), problemId);

        clsDayStorage::saveDay(day);
        clsNeedToUpsolveStorage::saveNeedToUpsolve(upsolve);

        return true;
    }
};
