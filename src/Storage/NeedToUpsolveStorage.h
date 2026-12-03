#pragma once
#include "../Common/FileSystemManager.h"
#include "../Common/WorkspacePaths.h"
#include "../Models/Upsolve.h"

class clsNeedToUpsolveStorage {
public:
    static void saveNeedToUpsolve(clsNeedToUpsolve upsolve) {
        stringstream data;
        vector<clsUpsolveReference> problems = upsolve.getProblems();
        for (clsUpsolveReference P : problems) {
            data << quoted(P.getDate()) << ' '<< P.getProblemId() << '\n';
        }
        clsFileSystemManager::writeF(
            upsolve_dir(),
            data.str()
        );
    }
    static clsNeedToUpsolve loadNeedToUpsolve() {
        string content = clsFileSystemManager::readF(upsolve_dir());
        stringstream data(content);
        clsNeedToUpsolve upsolve;
        string date;
        int problemId;
        while (data >> quoted(date) >> problemId) {
            upsolve.addProblem(date, problemId);
        }
        return upsolve;
    }
};
