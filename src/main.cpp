#define NOMINMAX
#include <windows.h>
#include <shlobj.h>
#include <objbase.h>

#include <bits/stdc++.h>
using namespace std;
namespace fs = filesystem;

// Paths
fs::path WORKSPACE;
fs::path data_D()          { return WORKSPACE / "Data"; }
fs::path T_dir()     { return WORKSPACE / "Data"    / "Templates"; }
fs::path DT_dir()  { return WORKSPACE / "Data"    / "DailyTracker"; }
fs::path idx_dir()       { return WORKSPACE / "Indexes"; }
fs::path Tidx_dir()   { return WORKSPACE / "Indexes" / "Templates"; }
fs::path Didx_dir()       { return WORKSPACE / "Indexes" / "DailyTracker"; }
fs::path upsolve_dir() {return DT_dir() / "NeedToUpsolve.txt";}
// Useful functions
string getCurrentDate() {
    SYSTEMTIME currentTime;
    GetLocalTime(&currentTime);
    stringstream date;
    date << setfill('0')
         << setw(2) << currentTime.wDay << "-"
         << setw(2) << currentTime.wMonth << "-"
         << currentTime.wYear;
    return date.str();
}
// class FileSM to organize Files operations
class clsFileSystemManager {
public:
    static void createD(const fs::path& path) { fs::create_directories(path); }
    static void creatF(const fs::path& path) { ofstream file(path, ios::binary | ios::app); }
    static string readF(const fs::path& path) {
        ifstream file(path);
        stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }
    static void writeF(const fs::path& path, const string& content) {
        ofstream file(path);
        file << content;
    }
    static void copyF(const fs::path& source, const fs::path& destination) { fs::copy_file(source, destination); }
    static void renameP(const fs::path& source, const fs::path& destination) { fs::rename(source, destination); }
    static void deleteF(const fs::path& path) { fs::remove(path); }
    static void deleteD(const fs::path& path) { fs::remove_all(path); }
};

// Init Workspace
void init() {
    PWSTR rawPath = nullptr;
    HRESULT result = SHGetKnownFolderPath(
        FOLDERID_Desktop,
        0,
        nullptr,
        &rawPath
    );
    fs::path desktopPath(rawPath);
    CoTaskMemFree(rawPath);
    WORKSPACE = desktopPath / L"CP Workspace";
    if (fs::exists(WORKSPACE)) {return;}
    clsFileSystemManager::createD(T_dir());
    clsFileSystemManager::createD(DT_dir());
    clsFileSystemManager::createD(Tidx_dir());
    clsFileSystemManager::createD(Didx_dir());
    clsFileSystemManager::creatF(upsolve_dir());
    clsFileSystemManager::creatF(
        Tidx_dir() / "Categories.txt"
    );
    clsFileSystemManager::creatF(
        Didx_dir() / "Days.txt");
}
// Data Modles

// Class Problem

// Class Problem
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

        if (state == 1) {
            State_ = "Accepted";
        }
        else if (state == 2) {
            State_ = "Hint";
        }
        else {
            State_ = "Upsolve";
        }
    }

    clsProblem(int id, string link, int state, int time,
               string topic, string notes) {
        Id_ = id;
        Link_ = link;

        if (state == 1) {
            State_ = "Accepted";
        }
        else if (state == 2) {
            State_ = "Hint";
        }
        else {
            State_ = "Upsolve";
        }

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

// Class Day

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

    vector<clsProblem> getProblems() {
        return Problems_;
    }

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

    int addProblem(string link, int state, int time,
                   string topic, string notes) {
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

// Class Template
class clsTemplate {
private:
    string Name_;
    string Extension_;

public:
    clsTemplate(string name, string extension) {
        Name_ = name;
        Extension_ = extension;
    }

    string getName() { return Name_; }
    string getExtension() { return Extension_; }
    string getFullName() { return Name_ + Extension_; }

    void setName(string name) { Name_ = name; }
    void setExtension(string extension) { Extension_ = extension; }
};

//Class category
class clsCategory {
private:
    int Id_;
    string Name_;
    vector<clsTemplate> Templates_;

public:
    clsCategory(int id, string name) {
        Id_ = id;
        Name_ = name;
    }

    clsCategory(int id, string name, vector<clsTemplate> templates) {
        Id_ = id;
        Name_ = name;
        Templates_ = templates;
    }

    int getId() { return Id_; }
    string getName() { return Name_; }

    vector<clsTemplate> getTemplates() {
        return Templates_;
    }

    void setName(string name) {
        Name_ = name;
    }

    void addTemplate(clsTemplate T) {
        Templates_.push_back(T);
    }

    clsTemplate* getTemplate(string fullName) {
        for (clsTemplate& T : Templates_) {
            if (T.getFullName() == fullName) {
                return &T;
            }
        }

        return nullptr;
    }

    bool removeTemplate(string fullName) {
        for (auto it = Templates_.begin(); it != Templates_.end(); it++) {
            if (it->getFullName() == fullName) {
                Templates_.erase(it);
                return true;
            }
        }

        return false;
    }
};

// Class categories
class clsCategories {
private:
    vector<clsCategory> Categories_;
    int NextCategoryId_ = 1;

public:
    clsCategories() {}

    clsCategories(int nextId, vector<clsCategory> categories) {
        NextCategoryId_ = nextId;
        Categories_ = categories;
    }

    int getNextCategoryId() {
        return NextCategoryId_;
    }

    vector<clsCategory> getCategories() {
        return Categories_;
    }

    clsCategory* getCategory(int id) {
        for (clsCategory& C : Categories_) {
            if (C.getId() == id) {
                return &C;
            }
        }

        return nullptr;
    }

    int addCategory(string name) {
        clsCategory C(NextCategoryId_, name);
        Categories_.push_back(C);

        return NextCategoryId_++;
    }

    bool removeCategory(int id) {
        for (auto it = Categories_.begin(); it != Categories_.end(); it++) {
            if (it->getId() == id) {
                Categories_.erase(it);
                return true;
            }
        }
        return false;
    }
};

// Class needtoupsole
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

    void addProblem(string date, int problemId) {
        clsUpsolveReference P(date, problemId);
        Problems_.push_back(P);
    }

    bool removeProblem(string date, int problemId) {
        for (auto it = Problems_.begin(); it != Problems_.end(); it++) {
            if (it->getDate() == date &&
                it->getProblemId() == problemId) {

                Problems_.erase(it);
                return true;
                }
        }

        return false;
    }
};
int main() {
    init();
    return 0;
}