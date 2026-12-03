#pragma once
#include "../Common/FileSystemManager.h"
#include "../Common/WorkspacePaths.h"
#include "../Models/Day.h"

class clsDayStorage {
public:
    static void saveDay(clsDay day) {
        fs::path dayDir = DT_dir() / day.getDate();
        clsFileSystemManager::createD(dayDir);
        stringstream data;
        data << day.getNextProblemId() << '\n';
        vector<clsProblem> problems = day.getProblems();
        for (clsProblem P : problems) {
            data << "PROBLEM "<< P.getId() << ' '<< P.getState() << ' ';
            if (P.getState() == "Upsolve") {data << quoted(P.getLink()) << '\n';}
            else {
                data << P.getTime() << ' '<< quoted(P.getLink()) << ' '<< quoted(P.getTopic()) << ' '<< quoted(P.getNotes()) << '\n';
            }
        }
        clsFileSystemManager::writeF(dayDir / "Day.txt",data.str());
    }
    static bool createDay() {
        clsDay day;
        fs::path dayFile = DT_dir() / day.getDate() / "Day.txt";
        if (fs::exists(dayFile)) return false;
        saveDay(day);
        return true;
    }
    static clsDay loadDay(string date) {
        string content = clsFileSystemManager::readF(DT_dir() / date / "Day.txt");
        stringstream data(content);
        int nextId = 1;
        data >> nextId;
        string line;
        getline(data, line);
        vector<clsProblem> problems;
        while (getline(data, line)) {
            if (line.empty()) continue;
            stringstream row(line);
            string type, state, link, topic, notes;
            int id, time;
            if (!(row >> type)) continue;
            if (type == "PROBLEM") {
                if (!(row >> id)) continue;
            }
            else if (type.size() > 7 && type.substr(0, 7) == "PROBLEM") {
                stringstream idData(type.substr(7));
                if (!(idData >> id)) continue;
            }
            else {
                continue;
            }
            if (!(row >> state)) continue;
            if (state == "Upsolve") {
                if (!(row >> quoted(link))) continue;
                clsProblem P(id, link, 3);
                problems.push_back(P);
            }
            else if (state == "Accepted" || state == "Hint") {
                if (!(row >> time>> quoted(link)>> quoted(topic)>> quoted(notes))) continue;
                int stateCode = (state == "Accepted" ? 1 : 2);
                clsProblem P(id, link, stateCode, time, topic, notes);
                problems.push_back(P);
            }
        }
        return clsDay(date, nextId, problems);
    }
};

//-----------------------------------------------------------------------------------------------------
