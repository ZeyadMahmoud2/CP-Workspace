#pragma once
#include "../Common/Includes.h"

// Data Modles ----------------------------------------------------------------------------------------

// Class Problem -------------------------------------------------------------------------------------
class clsProblem {
private:
    int Id_;
    string Link_;
    string State_;
    int Time_ = 0;
    string Topic_, notes_;
public:
    clsProblem(int id, string link, int state) {
        Id_ = id;
        Link_ = link;
        if (state == 1) {State_ = "Accepted";}
        else if (state == 2) {State_ = "Hint";}
        else {State_ = "Upsolve";}
    }
    clsProblem(int id, string link, int state, int time,string topic, string notes) {
        Id_ = id;
        Link_ = link;
        if (state == 1) {State_ = "Accepted";}
        else if (state == 2) {State_ = "Hint";}
        else {State_ = "Upsolve";}
        Time_ = time;
        Topic_ = topic;
        notes_ = notes;
    }
    int getId() { return Id_; }
    string getLink() { return Link_; }
    string getState() { return State_; }
    int getTime() { return Time_; }
    string getTopic() { return Topic_; }
    string getNotes() { return notes_; }
    void setTime(int t) { Time_ = t; }
    void setTopic(string t) { Topic_ = t; }
    void setNotes(string n) { notes_ = n; }
};
//-------------------------------------------------------------------------------------------------
