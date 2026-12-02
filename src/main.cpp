#define NOMINMAX
#include <windows.h>
#include <shlobj.h>
#include <objbase.h>

#include <bits/stdc++.h>
using namespace std;
namespace fs = filesystem;

// Paths----------------------------------------------------------------------------------
fs::path WORKSPACE;
fs::path data_D()          { return WORKSPACE / "Data"; }
fs::path T_dir()     { return WORKSPACE / "Data"    / "Templates"; }
fs::path DT_dir()  { return WORKSPACE / "Data"    / "DailyTracker"; }
fs::path idx_dir()       { return WORKSPACE / "Indexes"; }
fs::path Tidx_dir()   { return WORKSPACE / "Indexes" / "Templates"; }
fs::path Didx_dir()       { return WORKSPACE / "Indexes" / "DailyTracker"; }
fs::path upsolve_dir() {return DT_dir() / "NeedToUpsolve.txt";}
fs::path categories_data() {return T_dir() / "Categories.txt";}

// Useful functions------------------------------------------------------------------------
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
string normalizeText(string text) {
    for (char& c : text) {
        c = tolower(c);
        if (c == ' ') {
            c = '_';
        }
    }
    return text;
}
string readMultiLineContent() {
    string content, line;
    while (getline(cin, line)) {
        if (line == "00") {
            break;
        }
        content += line + '\n';
    }return content;}

// useful structs -------------------------------------------------------------------------------

struct clsCategoryIndexEntry {int Id;string Name;};
struct clsProblemIndexEntry {int Id;string Topic;string Notes;};
struct clsTemplateMatch {int TemplateIndex;};
struct clsCategorySearchGroup {int CategoryID;bool CategoryNameMatched = false;vector<clsTemplateMatch> Templates;};
struct clsProblemMatch {int ProblemID;};
struct clsDaySearchGroup {string Date;vector<clsProblemMatch> Problems;};

// class FileSM to organize Files operations---------------------------------------------------
class clsFileSystemManager {
public:
    static void createD(const fs::path& path) { fs::create_directories(path); }
    static void creatF(const fs::path& path) { ofstream file(path, ios::binary | ios::app); }
    static string readF(const fs::path& path) {
        ifstream file(path, ios::binary);
        stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }
    static void writeF(const fs::path& path, const string& content) {
        ofstream file(path, ios::binary | ios::trunc);
        file.write(content.data(), static_cast<streamsize>(content.size()));
        file.flush();
    }
    static void copyF(const fs::path& source, const fs::path& destination) { fs::copy_file(source, destination); }
    static void renameP(const fs::path& source, const fs::path& destination) { fs::rename(source, destination); }
    static void deleteF(const fs::path& path) { fs::remove(path); }
    static void deleteD(const fs::path& path) { fs::remove_all(path); }
};
//--------------------------------------------------------------------------------------------------
// Init Workspace--------------------------------------------------------------------------------------
void init() {
    PWSTR rawPath = nullptr;
    HRESULT result = SHGetKnownFolderPath(FOLDERID_Desktop,0,nullptr,&rawPath);
    fs::path desktopPath(rawPath);
    CoTaskMemFree(rawPath);
    WORKSPACE = desktopPath / L"CP Workspace";
    if (fs::exists(WORKSPACE)) {return;}
    clsFileSystemManager::createD(T_dir());
    clsFileSystemManager::createD(DT_dir());
    clsFileSystemManager::createD(Tidx_dir());
    clsFileSystemManager::createD(Didx_dir());
    clsFileSystemManager::creatF(upsolve_dir());
    clsFileSystemManager::creatF(Tidx_dir() / "Categories.txt");
    clsFileSystemManager::creatF(categories_data());
    clsFileSystemManager::creatF(Didx_dir() / "Days.txt");
}
//---------------------------------------------------------------------------------------------------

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

// Class Template-------------------------------------------------------------------------------------------------------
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
class clsTemplateStorage {
public:
    static bool templateNameExists(string categoryName, string name) {
        fs::path categoryPath = T_dir() / categoryName;

        if (!fs::exists(categoryPath)) return false;

        for (auto& entry : fs::directory_iterator(categoryPath)) {
            if (entry.is_regular_file() &&
                normalizeText(entry.path().stem().string()) == normalizeText(name)) {
                return true;
                }
        }

        return false;
    }
    static fs::path getTemplatePath(string categoryName, clsTemplate T) {
        return T_dir() / categoryName / T.getFullName();
    }

    static vector<clsTemplate> loadTemplates(string categoryName) {
        vector<clsTemplate> templates;

        fs::path categoryPath = T_dir() / categoryName;

        for (auto& entry : fs::directory_iterator(categoryPath)) {
            if (entry.is_regular_file()) {
                string name = entry.path().stem().string();
                string extension = entry.path().extension().string();

                clsTemplate T(name, extension);
                templates.push_back(T);
            }
        }

        return templates;
    }

    static bool createTemplate(string categoryName, clsTemplate T, string content) {
        if (templateNameExists(categoryName, T.getName())) {
            return false;
        }

        clsFileSystemManager::createD(T_dir() / categoryName);

        clsFileSystemManager::writeF(
            getTemplatePath(categoryName, T),
            content
        );

        return true;
    }
    static bool copyTemplate(fs::path source, string categoryName, clsTemplate T) {
        if (templateNameExists(categoryName, T.getName())) {
            return false;
        }

        clsFileSystemManager::createD(T_dir() / categoryName);

        clsFileSystemManager::copyF(
            source,
            getTemplatePath(categoryName, T)
        );

        return true;
    }

    static string readTemplate(string categoryName, clsTemplate T) {
        return clsFileSystemManager::readF(
            getTemplatePath(categoryName, T)
        );
    }

    static void editTemplate(string categoryName, clsTemplate T, string content) {
        clsFileSystemManager::writeF(
            getTemplatePath(categoryName, T),
            content
        );
    }
    static bool renameTemplate(string categoryName, clsTemplate& T, string newName) {
        if (normalizeText(T.getName()) == normalizeText(newName)) {
            return true;
        }

        if (templateNameExists(categoryName, newName)) {
            return false;
        }

        fs::path newPath = T_dir() / categoryName /
                           (newName + T.getExtension());

        clsFileSystemManager::renameP(
            getTemplatePath(categoryName, T),
            newPath
        );

        T.setName(newName);

        return true;
    }
    static void deleteTemplate(string categoryName, clsTemplate T) {
        clsFileSystemManager::deleteF(
            getTemplatePath(categoryName, T)
        );
    }
};

//Class category--------------------------------------------------------------------------------------------------------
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
    bool categoryNameExists(string name) {
        for (clsCategory& C : Categories_) {
            if (normalizeText(C.getName()) == normalizeText(name)) {
                return true;
            }
        }

        return false;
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
        if (categoryNameExists(name)) {
            return -1;
        }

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
class clsCategoriesStorage {
public:
    static void saveCategories(clsCategories categories) {
        stringstream data;

        data << categories.getNextCategoryId() << '\n';

        vector<clsCategory> list = categories.getCategories();

        for (clsCategory C : list) {
            data << C.getId() << ' '
                 << quoted(C.getName()) << '\n';
        }

        clsFileSystemManager::writeF(
            categories_data(),
            data.str()
        );
    }
    static clsCategories loadCategories() {
        string content = clsFileSystemManager::readF(categories_data());

        stringstream data(content);

        int nextId = 1;
        data >> nextId;

        vector<clsCategory> categories;

        int id;
        string name;

        while (data >> id >> quoted(name)) {
            vector<clsTemplate> templates;

            fs::path categoryPath = T_dir() / name;

            if (fs::exists(categoryPath)) {
                templates = clsTemplateStorage::loadTemplates(name);
            }

            clsCategory C(id, name, templates);
            categories.push_back(C);
        }

        return clsCategories(nextId, categories);
    }
    static int addCategory(clsCategories& categories, string name) {
        int id = categories.addCategory(name);

        if (id == -1) {
            return -1;
        }

        clsFileSystemManager::createD(T_dir() / name);

        saveCategories(categories);

        return id;
    }
    static bool renameCategory(clsCategories& categories, int id, string newName) {
        clsCategory* C = categories.getCategory(id);

        if (C == nullptr) return false;

        if (normalizeText(C->getName()) == normalizeText(newName)) {
            return true;
        }

        if (categories.categoryNameExists(newName)) {
            return false;
        }

        string oldName = C->getName();

        fs::path oldPath = T_dir() / oldName;
        fs::path newPath = T_dir() / newName;

        if (fs::exists(oldPath)) {
            clsFileSystemManager::renameP(oldPath, newPath);
        }

        C->setName(newName);

        saveCategories(categories);

        return true;
    }
    static bool deleteCategory(clsCategories& categories, int id) {
        clsCategory* C = categories.getCategory(id);

        if (C == nullptr) return false;

        string name = C->getName();

        fs::path categoryPath = T_dir() / name;

        if (fs::exists(categoryPath)) {
            clsFileSystemManager::deleteD(categoryPath);
        }

        categories.removeCategory(id);

        saveCategories(categories);

        return true;
    }
};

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

// index managment------------------------------------------------------------------------------------------------------
class clsCategoriesIndex{
private:
    vector<clsCategoryIndexEntry> Categories_;
    clsSearchableIndex SearchableIndex_;
public:
    void addCategory(int id, string name) {
        Categories_.push_back({id, name});
        SearchableIndex_.addSegment(name, id);
    }
    void build() {SearchableIndex_.build();}
    vector<int> search(string pattern) {return SearchableIndex_.search(pattern);}
    vector<clsCategoryIndexEntry> getCategories() {return Categories_;}
};
class clsCategoryTemplateIndex {
private:
    int CategoryID_;
    vector<clsTemplate> Templates_;
    clsSearchableIndex SearchableIndex_;

public:
    clsCategoryTemplateIndex(int categoryId) {
        CategoryID_ = categoryId;
    }
    void addTemplate(clsTemplate T) {
        int id = (int)(Templates_.size());

        Templates_.push_back(T);

        SearchableIndex_.addSegment(
            T.getFullName(), id
        );
    }
    void build() {
        SearchableIndex_.build();
    }
    vector<int> search(string pattern) {
        return SearchableIndex_.search(pattern);
    }
    int getCategoryID() {
        return CategoryID_;
    }
    clsTemplate* getTemplate(int id) {
        if (id < 0 || id >= (int)(Templates_.size())) {
            return nullptr;
        }
        return &Templates_[id];
    }
    vector<clsTemplate> getTemplates() {
        return Templates_;
    }
};
class clsDaysIndex {
private:
    vector<string> Dates_;
public:
    void addDay(string date) {
        Dates_.push_back(date);
    }
    bool removeDay(string date) {
        for (auto it = Dates_.begin(); it != Dates_.end(); it++) {
            if (*it == date) {
                Dates_.erase(it);
                return true;
            }
        }

        return false;
    }
    vector<string> getDates() {
        return Dates_;
    }
    int getDaysCount() {
        return (int)(Dates_.size());
    }
};
class clsDayProblemsIndex {
private:
    vector<clsProblemIndexEntry> Problems_;
    clsSearchableIndex SearchableIndex_;

public:
    void addProblem(int problemId, string topic, string notes) {
        Problems_.push_back({problemId, topic, notes});

        SearchableIndex_.addSegment(topic, problemId, "TOPIC");
        SearchableIndex_.addSegment(notes, problemId, "NOTES");
    }
    void build() {
        SearchableIndex_.build();
    }
    vector<int> search(string pattern) {
        return SearchableIndex_.search(pattern);
    }
    vector<clsProblemIndexEntry> getProblems() {
        return Problems_;
    }
};
class clsIndexBuilder {
public:
    static clsCategoriesIndex buildCategoriesIndex() {
        clsCategories categories =
            clsCategoriesStorage::loadCategories();
        clsCategoriesIndex index;
        vector<clsCategory> list = categories.getCategories();
        for (clsCategory C : list) {
            index.addCategory(C.getId(), C.getName());
        }
        index.build();
        return index;
    }
    static clsCategoryTemplateIndex buildCategoryTemplateIndex(clsCategory category) {
        clsCategoryTemplateIndex index(category.getId());

        vector<clsTemplate> templates = category.getTemplates();

        for (clsTemplate T : templates) {
            index.addTemplate(T);
        }

        index.build();

        return index;
    }
    static clsDayProblemsIndex buildDayProblemsIndex(string date) {
        clsDay day = clsDayStorage::loadDay(date);
        clsDayProblemsIndex index;
        vector<clsProblem> problems = day.getProblems();
        for (clsProblem P : problems) {
            if (P.getState() == "Upsolve") continue;
            index.addProblem(
                P.getId(),
                P.getTopic(),
                P.getNotes()
            );
        }
        index.build();

        return index;
    }
    static clsDaysIndex buildDaysIndex() {
        clsDaysIndex index;
        vector<string> dates;
        for (auto& entry : fs::directory_iterator(DT_dir())) {
            if (entry.is_directory() &&
                fs::exists(entry.path() / "Day.txt")) {
                dates.push_back(entry.path().filename().string());
                }
        }
        sort(dates.begin(), dates.end(),
             [](const string& a, const string& b) {
                 string dateA = a.substr(6, 4) + a.substr(3, 2) + a.substr(0, 2);
                 string dateB = b.substr(6, 4) + b.substr(3, 2) + b.substr(0, 2);
                 return dateA > dateB;
             });
        for (string date : dates) {
            index.addDay(date);
        }
        return index;
    }
};
class clsIndexStorage {
public:
    static void saveCategoriesIndex(clsCategoriesIndex index) {
        stringstream data;
        vector<clsCategoryIndexEntry> categories =index.getCategories();
        for (clsCategoryIndexEntry C : categories) {
            data << C.Id << ' '
                 << quoted(C.Name) << '\n';
        }
        clsFileSystemManager::writeF(Tidx_dir() / "Categories.txt",data.str());
    }
    static clsCategoriesIndex loadCategoriesIndex() {
        string content = clsFileSystemManager::readF(
            Tidx_dir() / "Categories.txt"
        );
        stringstream data(content);
        clsCategoriesIndex index;
        int id;
        string name;
        while (data >> id >> quoted(name)) {
            index.addCategory(id, name);
        }
        index.build();
        return index;
    }
    static void saveCategoryTemplateIndex(clsCategoryTemplateIndex index) {
        stringstream data;

        vector<clsTemplate> templates = index.getTemplates();

        for (clsTemplate T : templates) {
            data << quoted(T.getName()) << ' '
                 << quoted(T.getExtension()) << '\n';
        }

        clsFileSystemManager::writeF(
            Tidx_dir() / (to_string(index.getCategoryID()) + ".txt"),
            data.str()
        );
    }
    static clsCategoryTemplateIndex loadCategoryTemplateIndex(int categoryId) {
        clsCategoryTemplateIndex index(categoryId);
        string content = clsFileSystemManager::readF(
            Tidx_dir() / (to_string(categoryId) + ".txt")
        );
        stringstream data(content);
        string name, extension;
        while (data >> quoted(name) >> quoted(extension)) {
            clsTemplate T(name, extension);
            index.addTemplate(T);
        }
        index.build();
        return index;
    }
    static void saveDayProblemsIndex(string date, clsDayProblemsIndex index) {
        stringstream data;
        vector<clsProblemIndexEntry> problems = index.getProblems();
        for (clsProblemIndexEntry P : problems) {
            data << P.Id << ' '
                 << quoted(P.Topic) << ' '
                 << quoted(P.Notes) << '\n';
        }
        clsFileSystemManager::writeF(
            Didx_dir() / (date + ".txt"),
            data.str()
        );
    }
    static clsDayProblemsIndex loadDayProblemsIndex(string date) {
        clsDayProblemsIndex index;
        string content = clsFileSystemManager::readF(
            Didx_dir() / (date + ".txt")
        );
        stringstream data(content);
        int id;
        string topic, notes;
        while (data >> id >> quoted(topic) >> quoted(notes)) {
            index.addProblem(id, topic, notes);
        }
        index.build();
        return index;
    }
    static void saveDaysIndex(clsDaysIndex index) {
        stringstream data;
        vector<string> dates = index.getDates();
        for (string date : dates) {
            data << quoted(date) << '\n';
        }
        clsFileSystemManager::writeF(
            Didx_dir() / "Days.txt",
            data.str()
        );
    }
    static clsDaysIndex loadDaysIndex() {
        clsDaysIndex index;
        string content = clsFileSystemManager::readF(
            Didx_dir() / "Days.txt"
        );
        stringstream data(content);
        string date;
        while (data >> quoted(date)) {
            index.addDay(date);
        }
        return index;
    }
};
class clsIndexManager {
private:
    clsCategoriesIndex CategoriesIndex_;
    vector<clsCategoryTemplateIndex> CategoryTemplateIndexes_;
    clsDaysIndex DaysIndex_;
    vector<pair<string, clsDayProblemsIndex>> DayProblemsIndexes_;
public:
    bool renameCategory(clsCategories& categories, int id, string newName) {
        if (!clsCategoriesStorage::renameCategory(categories, id, newName)) {
            return false;
        }
        rebuildCategoriesIndex();
        return true;
    }
    bool startDay() {
        if (!clsDailyTrackerStorage::startDay()) {
            return false;
        }
        addDay(getCurrentDate());
        return true;
    }
    bool deleteCategory(clsCategories& categories, int id) {
        if (!clsCategoriesStorage::deleteCategory(categories, id)) {
            return false;
        }
        removeCategoryTemplateIndex(id);
        return true;
    }
    bool addTemplate(clsCategory& category, clsTemplate T, string content) {
        if (!clsTemplateStorage::createTemplate(category.getName(), T, content)) {
            return false;}
        category.addTemplate(T);
        return rebuildCategoryTemplateIndex(category.getId());
    }
    bool importTemplate(clsCategory& category, fs::path source, clsTemplate T) {
        if (!clsTemplateStorage::copyTemplate(source, category.getName(), T)) {
            return false;
        }
        category.addTemplate(T);
        return rebuildCategoryTemplateIndex(category.getId());
    }
    bool renameTemplate(clsCategory& category, clsTemplate& T, string newName) {
        if (!clsTemplateStorage::renameTemplate(category.getName(), T, newName)) {
            return false;
        }
        return rebuildCategoryTemplateIndex(category.getId());
    }
    bool deleteTemplate(clsCategory& category, clsTemplate T) {
        clsTemplateStorage::deleteTemplate(category.getName(), T);
        category.removeTemplate(T.getFullName());
        return rebuildCategoryTemplateIndex(category.getId());
    }
    int addProblem(clsDay& day, string link, int state,int time, string topic, string notes) {
        int id = clsDailyTrackerStorage::addProblem(day, link, state, time, topic, notes);
        rebuildDayProblemsIndex(day.getDate());
        return id;
    }
    bool editProblemTopic(clsDay& day, int problemId, string topic) {
        if (!clsDailyTrackerStorage::editProblemTopic(day, problemId, topic)) {return false;}
        return rebuildDayProblemsIndex(day.getDate());
    }
    bool editProblemNotes(clsDay& day, int problemId, string notes) {
        if (!clsDailyTrackerStorage::editProblemNotes(day, problemId, notes)) {
            return false;
        }
        return rebuildDayProblemsIndex(day.getDate());
    }
    bool editProblemTime(clsDay& day, int problemId, int time) {
        return clsDailyTrackerStorage::editProblemTime(day, problemId, time);
    }
    bool removeProblem(clsDay& day, clsNeedToUpsolve& upsolve, int problemId) {
        if (!clsDailyTrackerStorage::removeProblem(day, upsolve, problemId)) {
            return false;
        }
        return rebuildDayProblemsIndex(day.getDate());
    }
    bool removeFromNeedToUpsolve(clsNeedToUpsolve& upsolve,string date,int problemId) {
        return clsDailyTrackerStorage::removeFromNeedToUpsolve(
            upsolve, date, problemId
        );
    }
    int addUpsolveProblem(clsDay& day,clsNeedToUpsolve& upsolve,string link) {
        return clsDailyTrackerStorage::addUpsolveProblem(day, upsolve, link);
    }
    void rebuildCategoriesIndex() {
        CategoriesIndex_ = clsIndexBuilder::buildCategoriesIndex();
        clsIndexStorage::saveCategoriesIndex(CategoriesIndex_);
    }
    bool rebuildCategoryTemplateIndex(int categoryId) {
        clsCategories categories = clsCategoriesStorage::loadCategories();
        clsCategory* C = categories.getCategory(categoryId);
        if (C == nullptr) return false;
        clsCategoryTemplateIndex index =
            clsIndexBuilder::buildCategoryTemplateIndex(*C);
        bool found = false;
        for (clsCategoryTemplateIndex& current : CategoryTemplateIndexes_) {
            if (current.getCategoryID() == categoryId) {
                current = index;
                found = true;
                break;
            }
        }
        if (!found) {
            CategoryTemplateIndexes_.push_back(index);
        }
        clsIndexStorage::saveCategoryTemplateIndex(index);
        return true;
    }
    bool rebuildDayProblemsIndex(string date) {
        clsDayProblemsIndex index =clsIndexBuilder::buildDayProblemsIndex(date);
        bool found = false;
        for (auto& entry : DayProblemsIndexes_) {
            if (entry.first == date) {
                entry.second = index;
                found = true;
                break;
            }
        }
        if (!found) {
            DayProblemsIndexes_.push_back({date, index});
        }
        clsIndexStorage::saveDayProblemsIndex(date, index);
        return true;
    }
    void rebuildDaysIndex() {
        DaysIndex_ = clsIndexBuilder::buildDaysIndex();
        clsIndexStorage::saveDaysIndex(DaysIndex_);
    }
    void removeCategoryTemplateIndex(int categoryId) {
        for (auto it = CategoryTemplateIndexes_.begin();
             it != CategoryTemplateIndexes_.end(); it++) {

            if (it->getCategoryID() == categoryId) {
                CategoryTemplateIndexes_.erase(it);
                break;
            }
             }
        clsFileSystemManager::deleteF(
            Tidx_dir() / (to_string(categoryId) + ".txt")
        );
        rebuildCategoriesIndex();
    }
    clsCategoriesIndex& getCategoriesIndex() {
        return CategoriesIndex_;
    }
    clsDaysIndex& getDaysIndex() {
        return DaysIndex_;
    }
    clsCategoryTemplateIndex* getCategoryTemplateIndex(int categoryId) {
        for (clsCategoryTemplateIndex& index : CategoryTemplateIndexes_) {
            if (index.getCategoryID() == categoryId) {
                return &index;
            }
        }
        return nullptr;
    }
    clsDayProblemsIndex* getDayProblemsIndex(string date) {
        for (auto& entry : DayProblemsIndexes_) {
            if (entry.first == date) {
                return &entry.second;
            }
        }
        return nullptr;
    }
    void loadIndexes(){
        CategoryTemplateIndexes_.clear();
        DayProblemsIndexes_.clear();
        fs::path categoriesPath = Tidx_dir() / "Categories.txt";
        if (fs::exists(categoriesPath) && fs::file_size(categoriesPath) > 0) {
            CategoriesIndex_ = clsIndexStorage::loadCategoriesIndex();
        }
        else {
            CategoriesIndex_ = clsIndexBuilder::buildCategoriesIndex();
            clsIndexStorage::saveCategoriesIndex(CategoriesIndex_);
        }
        fs::path daysPath = Didx_dir() / "Days.txt";
        if (fs::exists(daysPath) && fs::file_size(daysPath) > 0) {
            DaysIndex_ = clsIndexStorage::loadDaysIndex();
        }
        else {
            DaysIndex_ = clsIndexBuilder::buildDaysIndex();
            clsIndexStorage::saveDaysIndex(DaysIndex_);
        }
        clsCategories categories = clsCategoriesStorage::loadCategories();
        for (clsCategory C : categories.getCategories()) {
            fs::path indexPath = Tidx_dir() / (to_string(C.getId()) + ".txt");
            clsCategoryTemplateIndex index(C.getId());
            if (fs::exists(indexPath) && fs::file_size(indexPath) > 0) {
                index = clsIndexStorage::loadCategoryTemplateIndex(C.getId());
            }
            else {
                index = clsIndexBuilder::buildCategoryTemplateIndex(C);
                clsIndexStorage::saveCategoryTemplateIndex(index);
            }
            CategoryTemplateIndexes_.push_back(index);
        }
        for (string date : DaysIndex_.getDates()) {
            fs::path indexPath = Didx_dir() / (date + ".txt");
            clsDayProblemsIndex index;
            if (fs::exists(indexPath) && fs::file_size(indexPath) > 0) {
                index = clsIndexStorage::loadDayProblemsIndex(date);
            }
            else {
                index = clsIndexBuilder::buildDayProblemsIndex(date);
                clsIndexStorage::saveDayProblemsIndex(date, index);
            }
            DayProblemsIndexes_.push_back({date, index});
        }
    }
    void addDay(string date) {
        rebuildDaysIndex();
        rebuildDayProblemsIndex(date);
    }
    void editTemplate(clsCategory& category, clsTemplate T, string content) {
        clsTemplateStorage::editTemplate(category.getName(), T, content);
    }
    void addCategory(int categoryId) {
        rebuildCategoriesIndex();
        rebuildCategoryTemplateIndex(categoryId);
    }
};

// template manager search engine -----------------------------------------------------------------
class clsTemplateSearchEngine {
private:
    clsCategoryTemplateIndex& Index_;
public:
    clsTemplateSearchEngine(clsCategoryTemplateIndex& index)
    : Index_(index) {}
    vector<clsTemplateMatch> search(string query) {
        vector<int> ids = Index_.search(query);
        vector<clsTemplateMatch> matches;
        for (int id : ids) {matches.push_back({id});}
        return matches;
    }
};
class clsCategoriesSearchEngine {
private:
    clsIndexManager& IndexManager_;
public:
    clsCategoriesSearchEngine(clsIndexManager& indexManager)
        : IndexManager_(indexManager) {}
    vector<clsCategorySearchGroup> search(string query) {
        vector<int> matchedCategoryIDs =IndexManager_.getCategoriesIndex().search(query);
        vector<clsCategoryIndexEntry> categories =
            IndexManager_.getCategoriesIndex().getCategories();
        vector<clsCategorySearchGroup> results;
        for (clsCategoryIndexEntry C : categories) {
            clsCategorySearchGroup group;
            group.CategoryID = C.Id;
            group.CategoryNameMatched =find(matchedCategoryIDs.begin(),matchedCategoryIDs.end(),C.Id) != matchedCategoryIDs.end();
            clsCategoryTemplateIndex* index =IndexManager_.getCategoryTemplateIndex(C.Id);
            if (index != nullptr) {
                clsTemplateSearchEngine engine(*index);
                group.Templates = engine.search(query);
            }
            if (group.CategoryNameMatched || !group.Templates.empty()) {
                results.push_back(group);
            }
        }
        return results;
    }
};

// Daily Tracker Search Engines----------------------
class clsDaySearchEngine {
private:
    clsDayProblemsIndex& Index_;
public:
    clsDaySearchEngine(clsDayProblemsIndex& index)
        : Index_(index) {}
    vector<clsProblemMatch> search(string query) {
        vector<int> ids = Index_.search(query);
        vector<clsProblemMatch> matches;
        for (int id : ids) {
            matches.push_back({id});
        }
        return matches;
    }
};
class clsDaysSearchEngine {
private:
    clsIndexManager& IndexManager_;
public:
    clsDaysSearchEngine(clsIndexManager& indexManager)
        : IndexManager_(indexManager) {}
    vector<clsDaySearchGroup> search(string query) {
        vector<clsDaySearchGroup> results;
        vector<string> dates =
            IndexManager_.getDaysIndex().getDates();
        for (string date : dates) {
            clsDayProblemsIndex* index =IndexManager_.getDayProblemsIndex(date);
            if (index == nullptr) continue;
            clsDaySearchEngine engine(*index);
            vector<clsProblemMatch> matches =engine.search(query);
            if (matches.empty()) continue;
            clsDaySearchGroup group;
            group.Date = date;
            group.Problems = matches;
            results.push_back(group);
        }
        return results;
    }
};
// globle managers------------------------------------------------------------------
clsIndexManager IndexManager;
class clsMainSearchEngine {
private:
    clsIndexManager& IndexManager_;

public:
    clsMainSearchEngine(clsIndexManager& indexManager): IndexManager_(indexManager) {}
    vector<clsCategorySearchGroup> searchTemplates(string query) {
        clsCategoriesSearchEngine engine(IndexManager_);
        return engine.search(query);
    }
    vector<clsDaySearchGroup> searchProblems(string query) {
        clsDaysSearchEngine engine(IndexManager_);
        return engine.search(query);
    }
};


// template pages -------------------

bool displayTemplatePage(string categoryName, clsTemplate T);
bool categoryPage(clsCategories& categories, int categoryId);
bool templateSearchPage(clsCategories& categories) {
    clsCategoriesSearchEngine engine(IndexManager);
    while (true) {
        cout << "================================\n";
        cout << "          GLOBAL SEARCH\n";
        cout << "================================\n\n";
        string query;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Search Query: ";
        getline(cin, query);
        vector<clsCategorySearchGroup> results = engine.search(query);
        cout << "\n================================\n";
        cout << "          SEARCH RESULTS\n";
        cout << "================================\n\n";
        for (int i = 0; i < (int)(results.size()); i++) {
            clsCategory* category =categories.getCategory(results[i].CategoryID);
            cout << i + 1 << ". " << category->getName() << '\n';
            clsCategoryTemplateIndex* index =
                IndexManager.getCategoryTemplateIndex(results[i].CategoryID);
            for (int j = 0; j < (int)(results[i].Templates.size()); j++) {
                clsTemplate* T = index->getTemplate(
                    results[i].Templates[j].TemplateIndex
                );
                cout << "   " << i + 1 << "." << j + 1<< " " << T->getFullName() << '\n';
            }
            cout << '\n';
        }
        int searchAgain = (int)(results.size()) + 1;
        int returnPrevious = (int)(results.size()) + 2;
        cout << searchAgain << ". Search Again\n";
        cout << returnPrevious << ". Return to Previous\n\n";
        cout << "Choose an option: ";
        string choice;
        cin >> choice;
        if (choice == to_string(searchAgain)) continue;
        if (choice == to_string(returnPrevious)) return false;
        size_t dot = choice.find('.');
        int categoryChoice = stoi(choice.substr(0, dot));
        if (categoryChoice < 1 ||categoryChoice > (int)(results.size())) {
            continue;
        }
        clsCategorySearchGroup group = results[categoryChoice - 1];
        clsCategory* category = categories.getCategory(group.CategoryID);

        if (dot == string::npos) {
            if (categoryPage(categories, group.CategoryID))
                return true;

            return false;
        }
        int templateChoice = stoi(choice.substr(dot + 1));
        if (templateChoice < 1 ||
            templateChoice > (int)(group.Templates.size())) {
            continue;
        }
        clsCategoryTemplateIndex* index =IndexManager.getCategoryTemplateIndex(group.CategoryID);
        clsTemplate* T = index->getTemplate(
            group.Templates[templateChoice - 1].TemplateIndex
        );
        if (displayTemplatePage(category->getName(), *T))
            return true;
        if (categoryPage(categories, group.CategoryID))
            return true;
        return false;
    }
}
void addCategoryPage(clsCategories& categories) {
    cout << "================================\n";
    cout << "          ADD CATEGORY\n";
    cout << "================================\n\n";
    string name;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Category Name: ";
    getline(cin, name);
    int id = clsCategoriesStorage::addCategory(categories, name);
    if (id == -1) {
        cout << "\nCategory already exists.\n";
        return;
    }
    IndexManager.addCategory(id);
    cout << "\nCategory added successfully.\n";
}
void editCategoriesPage(clsCategories& categories) {
    while (true) {
        cout << "================================\n";
        cout << "          EDIT CATEGORY\n";
        cout << "================================\n\n";
        cout << "1. Rename Category\n";
        cout << "2. Delete Category\n";
        cout << "3. Return to Previous\n\n";
        vector<clsCategory> list = categories.getCategories();
        cout << "--------------------------------\n";
        cout << "          CATEGORIES\n";
        cout << "--------------------------------\n\n";
        for (int i = 0; i < (int)(list.size()); i++) {
            cout << i + 4 << ". "<< list[i].getName() << '\n';
        }
        cout << "\n--------------------------------\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 3) {
            return;
        }
        if (choice != 1 && choice != 2) {
            continue;
        }
        if (list.empty()) {
            cout << "\nNo categories available.\n";
            continue;
        }
        cout << "Choose a Category: ";
        int categoryChoice;
        cin >> categoryChoice;
        if (categoryChoice < 4 ||categoryChoice - 4 >= (int)(list.size())) {
            continue;
        }
        int categoryId = list[categoryChoice - 4].getId();
        if (choice == 1) {
            string newName;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter New Category Name: ";
            getline(cin, newName);
            if (IndexManager.renameCategory(categories, categoryId, newName)) {
                cout << "\nCategory renamed successfully.\n";
            }else {
                cout << "\nCategory name already exists.\n";}
        }
        else {if (IndexManager.deleteCategory(categories, categoryId)) {cout << "\nCategory deleted successfully.\n";}}
    }
}
bool categorySearchPage(int categoryId, string categoryName) {
    clsCategoryTemplateIndex* index =IndexManager.getCategoryTemplateIndex(categoryId);
    if (index == nullptr) return false;
    clsTemplateSearchEngine engine(*index);
    while (true) {
        cout << "================================\n";
        cout << "          CATEGORY SEARCH\n";
        cout << "================================\n\n";
        string query;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Search Query: ";
        getline(cin, query);
        vector<clsTemplateMatch> matches = engine.search(query);
        cout << "\n================================\n";
        cout << "          SEARCH RESULTS\n";
        cout << "================================\n\n";
        if (matches.empty()) {
            cout << "No matching templates found.\n\n";
        }
        for (int i = 0; i < (int)(matches.size()); i++) {
            clsTemplate* T = index->getTemplate(matches[i].TemplateIndex);
            cout << i + 1 << ". " << T->getFullName() << '\n';
        }
        int searchAgain = (int)(matches.size()) + 1;
        int returnPrevious = (int)(matches.size()) + 2;

        cout << "\n" << searchAgain << ". Search Again\n";
        cout << returnPrevious << ". Return to Previous\n\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == searchAgain) continue;
        if (choice == returnPrevious) return false;
        if (choice < 1 || choice > (int)(matches.size())) {
            continue;
        }
        clsTemplate* T =index->getTemplate(matches[choice - 1].TemplateIndex);
        if (displayTemplatePage(categoryName, *T))
            return true;
        return false;
    }
}
void addTemplatePage(clsCategories& categories, int categoryId) {
    clsCategory* category = categories.getCategory(categoryId);
    if (category == nullptr) return;
    while (true) {
        cout << "================================\n";
        cout << "          ADD TEMPLATE\n";
        cout << "================================\n\n";
        cout << "1. New\n";
        cout << "2. Add File\n";
        cout << "3. Return to Previous\n\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 3) {
            return;
        }
        if (choice == 1) {
            string fileName;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nEnter File Name: ";
            getline(cin, fileName);
            fs::path path(fileName);
            clsTemplate T(path.stem().string(),path.extension().string());
            cout << "\nEnter Template Content:\n";
            cout << "Type 00 on a separate line to finish.\n\n";
            string content = readMultiLineContent();
            if (IndexManager.addTemplate(*category, T, content)) {
                cout << "\nTemplate created successfully.\n";
            }
            else {
                cout << "\nA Template with this name already exists.\n";
            }
        }
        else if (choice == 2) {
            while (true) {
                string sourcePath, name, extension;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nEnter Original File Path: ";
                getline(cin, sourcePath);
                cout << "Enter File Name: ";
                getline(cin, name);
                cout << "Enter File Extension: ";
                getline(cin, extension);
                if (!fs::exists(sourcePath) || !fs::is_regular_file(sourcePath)) {
                    cout << "\nInvalid File Path. Please try again.\n";
                    continue;
                }
                clsTemplate T(name, extension);
                if (IndexManager.importTemplate(*category, fs::path(sourcePath), T)) {
                    cout << "\nTemplate imported successfully.\n";
                }
                else {
                    cout << "\nA Template with this name already exists.\n";
                }
                break;
            }
        }
    }
}
void editTemplatePage(clsCategories& categories, int categoryId) {
    clsCategory* category = categories.getCategory(categoryId);
    if (category == nullptr) return;
    while (true) {
        cout << "================================\n";
        cout << "          EDIT TEMPLATE\n";
        cout << "================================\n\n";
        cout << "1. Rename Template\n";
        cout << "2. Remove Template\n";
        cout << "3. Edit\n";
        cout << "4. Return to Previous\n\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 4) return;
        if (choice < 1 || choice > 3) continue;
        vector<clsTemplate> templates = category->getTemplates();
        if (templates.empty()) {
            cout << "\nNo Templates available.\n";
            continue;
        }
        cout << "\n--------------------------------\n";
        cout << "            TEMPLATES\n";
        cout << "--------------------------------\n\n";
        for (int i = 0; i < (int)(templates.size()); i++) {
            cout << i + 1 << ". "<< templates[i].getFullName() << '\n';
        }
        cout << "\nChoose a Template: ";
        int templateChoice;
        cin >> templateChoice;
        if (templateChoice < 1 ||
            templateChoice > (int)(templates.size())) {
            continue;
        }
        clsTemplate* T = category->getTemplate(templates[templateChoice - 1].getFullName());
        if (choice == 1) {
            string newName;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter New Template Name: ";
            getline(cin, newName);
            if (IndexManager.renameTemplate(*category, *T, newName)) {
                cout << "\nTemplate renamed successfully.\n";
            }
            else {
                cout << "\nA Template with this name already exists.\n";
            }
        }
        else if (choice == 2) {
            IndexManager.deleteTemplate(*category, *T);
            cout << "\nTemplate deleted successfully.\n";}
        else if (choice == 3) {
            cout << "\n================================\n";
            cout << "       CURRENT CONTENT\n";
            cout << "================================\n\n";
            cout << clsTemplateStorage::readTemplate(category->getName(), *T);
            cout << "\n================================\n";
            cout << "         NEW CONTENT\n";
            cout << "================================\n\n";
            cout << "Type 00 on a separate line to finish.\n\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string content = readMultiLineContent();
            IndexManager.editTemplate(*category, *T, content);
            cout << "\nTemplate updated successfully.\n";
        }
    }
}
bool displayTemplatePage(string categoryName, clsTemplate T) {
    while (true) {
        cout << "================================\n";
        cout << "         DISPLAY TEMPLATE\n";
        cout << "================================\n\n";
        cout << "Template: " << T.getFullName() << "\n\n";
        cout << clsTemplateStorage::readTemplate(categoryName, T);
        cout << "\n\n--------------------------------\n";
        cout << "1. Return to Previous Page\n";
        cout << "2. Return to Main Menu\n\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 1) return false;
        if (choice == 2) return true;
    }
}
bool categoryPage(clsCategories& categories, int categoryId) {
    while (true) {
        clsCategory* category = categories.getCategory(categoryId);
        if (category == nullptr) return false ;
        cout << "================================\n";
        cout << "          " << category->getName() << '\n';
        cout << "================================\n\n";
        cout << "1. Search\n";
        cout << "2. Add Template\n";
        cout << "3. Edit Template\n";
        cout << "4. Return to Main Menu\n\n";
        cout << "--------------------------------\n";
        cout << "            TEMPLATES\n";
        cout << "--------------------------------\n\n";
        vector<clsTemplate> templates = category->getTemplates();
        for (int i = 0; i < (int)(templates.size()); i++) {
            cout << i + 5 << ". "<< templates[i].getFullName() << '\n';
        }
        cout << "\n--------------------------------\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 1) {
            if (categorySearchPage(categoryId, category->getName()))
                return true;
        }
        else if (choice == 2) {
            addTemplatePage(categories, categoryId);
        }
        else if (choice == 3) {
            editTemplatePage(categories, categoryId);
        }
        else if (choice == 4) {
            return true ;
        }
        else if (choice >= 5 &&choice - 5 < (int)(templates.size())) {
            if (displayTemplatePage(category->getName(), templates[choice - 5]))
                return true;
        }
    }
}
void templateManagerPage() {
    clsCategories categories =clsCategoriesStorage::loadCategories();
    while (true) {
        cout << "================================\n";
        cout << "        TEMPLATE MANAGER\n";
        cout << "================================\n\n";
        cout << "1. Search\n";
        cout << "2. Add Category\n";
        cout << "3. Edit Category\n";
        cout << "4. Return to Main Menu\n\n";
        cout << "--------------------------------\n";
        cout << "          CATEGORIES\n";
        cout << "--------------------------------\n\n";
        vector<clsCategory> list = categories.getCategories();
        for (int i = 0; i < (int)(list.size()); i++) {
            cout << i + 5 << ". " << list[i].getName() << '\n';
        }
        cout << "\n--------------------------------\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 1) {
            if (templateSearchPage(categories))
                return;
        }
        else if (choice == 2) {
            addCategoryPage(categories);
        }
        else if (choice == 3) {
            editCategoriesPage(categories);
        }
        else if (choice == 4) {
            return;
        }
        else if (choice >= 5 && choice - 5 < (int)(list.size())) {
            if (categoryPage(categories, list[choice - 5].getId()))
                return;
        }
    }
}
//-----------------------------------------------------------------------------------------

// daily tracker pages -------------------------------------------------------------------------------------
bool dailyTrackerPage();
bool dayPage(string date);
void needToUpsolvePage();
void daySearchPage(string date);
bool daysSearchPage();
void addProblemPage(clsDay& day, clsNeedToUpsolve& upsolve);
void editProblemPage(clsDay& day, clsNeedToUpsolve& upsolve);
bool dailyTrackerPage() {
    while (true) {
        cout << "================================\n";
        cout << "          DAILY TRACKER\n";
        cout << "================================\n\n";
        cout << "1. Search\n";
        cout << "2. Start Day\n";
        cout << "3. Need to Upsolve\n";
        cout << "4. Return to Main Menu\n\n";
        cout << "--------------------------------\n";
        cout << "             DAYS\n";
        cout << "--------------------------------\n\n";
        vector<string> dates = IndexManager.getDaysIndex().getDates();
        for (int i = 0; i < (int)(dates.size()); i++) {
            cout << i + 5 << ". " << dates[i] << '\n';
        }
        cout << "\n--------------------------------\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 1) {
            if (daysSearchPage())
                return true;
        }
        else if (choice == 2) {
            if (IndexManager.startDay()) {
                cout << "\nDay added successfully.\n";
            }
            else {
                cout << "\nToday's Day already exists.\n";
            }
        }
        else if (choice == 3) {
            needToUpsolvePage();}
        else if (choice == 4) {
            return true;}
        else if (choice >= 5 && choice - 5 < (int)(dates.size())) {
            if (dayPage(dates[choice - 5]))
                return true;
        }
    }
}
bool dayPage(string date) {
    while (true) {
        clsDay day = clsDayStorage::loadDay(date);
        cout << "================================\n";
        cout << "          DAILY TRACKER\n";
        cout << "================================\n\n";
        cout << "             " << day.getDate() << "\n\n";
        cout << "Total Minutes: " << day.getTotalMinutes() << '\n';
        cout << "--------------------------------\n";
        cout << "1. Search\n";
        cout << "2. Add Problem\n";
        cout << "3. Edit Problem\n";
        cout << "4. Return to Previous Page\n";
        cout << "5. Return to Main Menu\n\n";
        cout << "--------------------------------\n";
        cout << "             PROBLEMS\n";
        cout << "--------------------------------\n\n";
        vector<clsProblem> problems = day.getProblems();
        if (problems.empty()) {
            cout << "No Problems recorded for this day.\n\n";
        }
        for (clsProblem P : problems) {
            cout << "Problem " << P.getId() << "\n\n";
            cout << "Problem Link: " << P.getLink() << "\n\n";
            cout << "State: " << P.getState() << "\n\n";
            if (P.getState() != "Upsolve") {
                cout << "Time (minutes): " << P.getTime() << "\n\n";
                cout << "Topic: " << P.getTopic() << "\n\n";
                cout << "Notes: " << P.getNotes() << "\n\n";
            }
            cout << "--------------------------------\n\n";
        }
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 1) {
            daySearchPage(date);
        }
        else if (choice == 2) {
            clsNeedToUpsolve upsolve =clsNeedToUpsolveStorage::loadNeedToUpsolve();
            addProblemPage(day, upsolve);
        }
        else if (choice == 3) {
            clsNeedToUpsolve upsolve =clsNeedToUpsolveStorage::loadNeedToUpsolve();
            editProblemPage(day, upsolve);
        }
        else if (choice == 4) {return false;}
        else if (choice == 5) {
            return true;
        }
    }
}
void addProblemPage(clsDay& day, clsNeedToUpsolve& upsolve) {
    cout << "================================\n";
    cout << "          ADD PROBLEM\n";
    cout << "================================\n\n";
    string link;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Problem Link: ";
    getline(cin, link);
    cout << "\nChoose Problem State:\n\n";
    cout << "1. Accepted\n";
    cout << "2. Hint\n";
    cout << "3. Upsolve\n\n";
    cout << "Choose an option: ";
    int state;
    cin >> state;
    while (state < 1 || state > 3) {
        cout << "\nInvalid choice. Choose again: ";
        cin >> state;
    }
    if (state == 3) {
        IndexManager.addUpsolveProblem(day, upsolve, link);
        cout << "\nUpsolve Problem added successfully.\n";
        return;
    }
    int time;
    string topic, notes;
    cout << "\nEnter Time (minutes): ";
    cin >> time;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Topic (# if not specified): ";
    getline(cin, topic);
    cout << "Enter Notes (# if not specified): ";
    getline(cin, notes);
    IndexManager.addProblem(day, link, state, time, topic, notes);
    cout << "\nProblem added successfully.\n";
}
void editProblemPage(clsDay& day, clsNeedToUpsolve& upsolve) {
    while (true) {
        vector<clsProblem> problems = day.getProblems();
        if (problems.empty()) {
            cout << "\nNo Problems available.\n";
            return;
        }
        cout << "================================\n";
        cout << "          EDIT PROBLEM\n";
        cout << "================================\n\n";
        for (int i = 0; i < (int)(problems.size()); i++) {
            cout << i + 1 << ". " << problems[i].getLink()<< " (" << problems[i].getState() << ")\n";
        }
        cout << "\nChoose a Problem: ";
        int problemChoice;
        cin >> problemChoice;
        if (problemChoice < 1 ||
            problemChoice > (int)(problems.size())) {
            continue;
        }
        int problemId = problems[problemChoice - 1].getId();
        clsProblem* P = day.getProblem(problemId);
        while (true) {
            cout << "\n================================\n";
            cout << "          EDIT PROBLEM\n";
            cout << "================================\n\n";
            cout << "1. Remove\n";
            cout << "2. Edit Problem Time\n";
            cout << "3. Edit Problem Topic\n";
            cout << "4. Edit Problem Notes\n";
            cout << "5. Return to Previous Page\n\n";
            cout << "Choose an option: ";
            int choice;
            cin >> choice;
            if (choice == 5) return;
            if (choice == 1) {
                if (IndexManager.removeProblem(day, upsolve, problemId)) {
                    cout << "\nProblem removed successfully.\n";
                }
                break;
            }else if (choice == 2) {
                if (P->getState() == "Upsolve") {
                    cout << "\nUpsolve Problems do not have Time.\n";
                    continue;
                }
                int time;
                cout << "\nEnter New Time (minutes): ";
                cin >> time;
                IndexManager.editProblemTime(day, problemId, time);
                cout << "\nProblem Time updated successfully.\n";
            }
            else if (choice == 3) {
                if (P->getState() == "Upsolve") {
                    cout << "\nUpsolve Problems do not have Topic.\n";
                    continue;
                }
                string topic;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nEnter New Topic: ";
                getline(cin, topic);
                IndexManager.editProblemTopic(day, problemId, topic);
                cout << "\nProblem Topic updated successfully.\n";
            }
            else if (choice == 4) {
                if (P->getState() == "Upsolve") {
                    cout << "\nUpsolve Problems do not have Notes.\n";
                    continue;
                }
                string notes;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nEnter New Notes: ";
                getline(cin, notes);
                IndexManager.editProblemNotes(day, problemId, notes);
                cout << "\nProblem Notes updated successfully.\n";
            }
        }
    }
}
void needToUpsolvePage() {
    clsNeedToUpsolve upsolve =
        clsNeedToUpsolveStorage::loadNeedToUpsolve();
    while (true) {
        vector<clsUpsolveReference> problems = upsolve.getProblems();
        sort(problems.begin(), problems.end(),
             [](clsUpsolveReference a, clsUpsolveReference b) {
                 string dateA = a.getDate().substr(6, 4) +a.getDate().substr(3, 2) +a.getDate().substr(0, 2);
                 string dateB = b.getDate().substr(6, 4) +b.getDate().substr(3, 2) +b.getDate().substr(0, 2);
                 if (dateA != dateB) return dateA > dateB;
                 return a.getProblemId() > b.getProblemId();});
        cout << "================================\n";
        cout << "          NEED TO UPSOLVE\n";
        cout << "================================\n\n";
        cout << "1. Return to Main Menu\n\n";
        cout << "--------------------------------\n";
        cout << "Total Problems: " << problems.size() << "\n";
        cout << "--------------------------------\n\n";
        for (int i = 0; i < (int)(problems.size()); i++) {
            clsDay day = clsDayStorage::loadDay(problems[i].getDate());
            clsProblem* P = day.getProblem(problems[i].getProblemId());
            cout << i + 2 << ". " << P->getLink() << '\n';
            cout << "   Date: " << problems[i].getDate() << "\n\n";
        }
        cout << "--------------------------------\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 1) return;
        if (choice >= 2 && choice - 2 < (int)(problems.size())) {
            clsUpsolveReference selected = problems[choice - 2];
            IndexManager.removeFromNeedToUpsolve(upsolve,selected.getDate(),selected.getProblemId());
            cout << "\nProblem removed from Need to Upsolve.\n";
        }
    }
}
void daySearchPage(string date) {
    clsDayProblemsIndex* index =IndexManager.getDayProblemsIndex(date);
    if (index == nullptr) return;
    clsDaySearchEngine engine(*index);
    while (true) {
        cout << "================================\n";
        cout << "           DAY SEARCH\n";
        cout << "================================\n\n";
        string query;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Search Query: ";
        getline(cin, query);
        vector<clsProblemMatch> matches = engine.search(query);
        clsDay day = clsDayStorage::loadDay(date);
        cout << "\n================================\n";
        cout << "          SEARCH RESULTS\n";
        cout << "================================\n\n";
        if (matches.empty()) {cout << "No matching Problems found.\n\n";}
        for (int i = 0; i < (int)(matches.size()); i++) {
            clsProblem* P = day.getProblem(matches[i].ProblemID);
            cout << "Problem " << i + 1 << "\n\n";
            cout << "Problem Link: " << P->getLink() << "\n\n";
            cout << "State: " << P->getState() << "\n\n";
            cout << "Time (minutes): " << P->getTime() << "\n\n";
            cout << "Topic: " << P->getTopic() << "\n\n";
            cout << "Notes: " << P->getNotes() << "\n\n";
            cout << "--------------------------------\n\n";
        }
        cout << "1. Search Again\n";
        cout << "2. Return to Previous\n\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 1) continue;
        if (choice == 2) return;
    }
}
bool daysSearchPage() {
    clsDaysSearchEngine engine(IndexManager);
    while (true) {
        cout << "================================\n";
        cout << "          GLOBAL SEARCH\n";
        cout << "================================\n\n";
        string query;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Search Query: ";
        getline(cin, query);
        vector<clsDaySearchGroup> results = engine.search(query);
        cout << "\n================================\n";
        cout << "          SEARCH RESULTS\n";
        cout << "================================\n\n";
        if (results.empty()) {
            cout << "No matching Problems found.\n\n";
        }
        for (int i = 0; i < (int)(results.size()); i++) {
            cout << i + 1 << ". " << results[i].Date << "\n\n";
            clsDay day = clsDayStorage::loadDay(results[i].Date);
            for (clsProblemMatch match : results[i].Problems) {
                clsProblem* P = day.getProblem(match.ProblemID);
                cout << "Problem " << P->getId() << "\n\n";
                cout << "Problem Link: " << P->getLink() << "\n\n";
                cout << "State: " << P->getState() << "\n\n";
                if (P->getState() != "Upsolve") {
                    cout << "Time (minutes): " << P->getTime() << "\n\n";
                    cout << "Topic: " << P->getTopic() << "\n\n";
                    cout << "Notes: " << P->getNotes() << "\n\n";
                }
                cout << "--------------------------------\n\n";
            }
        }
        int searchAgain = (int)(results.size()) + 1;
        int returnPrevious = (int)(results.size()) + 2;
        cout << searchAgain << ". Search Again\n";
        cout << returnPrevious << ". Return to Previous\n\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == searchAgain) continue;
        if (choice == returnPrevious) return false;
        if (choice >= 1 && choice <= (int)(results.size())) {
            if (dayPage(results[choice - 1].Date))
                return true;
            return false;
        }
    }
}

// main menu  page---------------------------------
bool mainTemplateSearchPage(string& query, clsCategories& categories) {
    clsMainSearchEngine engine(IndexManager);
    while (true) {
        vector<clsCategorySearchGroup> results =engine.searchTemplates(query);
        cout << "\n================================\n";
        cout << "          SEARCH RESULTS\n";
        cout << "================================\n\n";
        for (int i = 0; i < (int)(results.size()); i++) {
            clsCategory* category =categories.getCategory(results[i].CategoryID);
            cout << i + 1 << ". " << category->getName() << '\n';
            clsCategoryTemplateIndex* index =IndexManager.getCategoryTemplateIndex(results[i].CategoryID);
            for (int j = 0; j < (int)(results[i].Templates.size()); j++) {
                clsTemplate* T = index->getTemplate(results[i].Templates[j].TemplateIndex);
                cout << "   " << i + 1 << "." << j + 1<< " " << T->getFullName() << '\n';
            }
            cout << '\n';
        }
        if (results.empty()) {
            cout << "No matching Templates found.\n\n";
        }
        int searchAgain = (int)(results.size()) + 1;
        int returnPrevious = (int)(results.size()) + 2;
        cout << searchAgain << ". Search Again\n";
        cout << returnPrevious << ". Return to Previous\n\n";
        cout << "Choose an option: ";
        string choice;
        cin >> choice;
        if (choice == to_string(searchAgain)) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nEnter Search Query: ";
            getline(cin, query);
            continue;
        }
        if (choice == to_string(returnPrevious))
            return false;
        size_t dot = choice.find('.');
        int categoryChoice = stoi(choice.substr(0, dot));
        if (categoryChoice < 1 ||categoryChoice > (int)(results.size())) {
            continue;
        }
        clsCategorySearchGroup group = results[categoryChoice - 1];
        clsCategory* category = categories.getCategory(group.CategoryID);
        if (dot == string::npos) {
            return categoryPage(categories, group.CategoryID);
        }
        int templateChoice = stoi(choice.substr(dot + 1));
        if (templateChoice < 1 ||templateChoice > (int)(group.Templates.size())) {
            continue;
        }
        clsCategoryTemplateIndex* index =IndexManager.getCategoryTemplateIndex(group.CategoryID);
        clsTemplate* T = index->getTemplate(group.Templates[templateChoice - 1].TemplateIndex);
        if (displayTemplatePage(category->getName(), *T))
            return true;
        return categoryPage(categories, group.CategoryID);
    }
}
bool mainProblemSearchPage(string& query) {
    clsMainSearchEngine engine(IndexManager);
    while (true) {
        vector<clsDaySearchGroup> results =
            engine.searchProblems(query);
        cout << "\n================================\n";
        cout << "          SEARCH RESULTS\n";
        cout << "================================\n\n";
        for (int i = 0; i < (int)(results.size()); i++) {
            cout << i + 1 << ". " << results[i].Date << "\n\n";
            clsDay day = clsDayStorage::loadDay(results[i].Date);
            for (clsProblemMatch match : results[i].Problems) {
                clsProblem* P = day.getProblem(match.ProblemID);
                cout << "Problem " << P->getId() << "\n\n";
                cout << "Problem Link: " << P->getLink() << "\n\n";
                cout << "State: " << P->getState() << "\n\n";
                if (P->getState() != "Upsolve") {
                    cout << "Time (minutes): " << P->getTime() << "\n\n";
                    cout << "Topic: " << P->getTopic() << "\n\n";
                    cout << "Notes: " << P->getNotes() << "\n\n";
                }
                cout << "--------------------------------\n\n";
            }
        }
        if (results.empty()) {
            cout << "No matching Problems found.\n\n";
        }
        int searchAgain = (int)(results.size()) + 1;
        int returnPrevious = (int)(results.size()) + 2;
        cout << searchAgain << ". Search Again\n";
        cout << returnPrevious << ". Return to Previous\n\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == searchAgain) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nEnter Search Query: ";
            getline(cin, query);
            continue;
        }
        if (choice == returnPrevious)return false;
        if (choice >= 1 && choice <= (int)(results.size())) {
            return dayPage(results[choice - 1].Date);
        }
    }
}
void mainSearchPage() {
    clsCategories categories = clsCategoriesStorage::loadCategories();
    while (true) {
        cout << "================================\n";
        cout << "             SEARCH\n";
        cout << "================================\n\n";
        string query;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Search Query: ";
        getline(cin, query);
        cout << "\n--------------------------------\n\n";
        cout << "1. Templates\n";
        cout << "2. Problems\n";
        cout << "3. Return to Main Menu\n\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 1) {
            if (mainTemplateSearchPage(query, categories))
                return;
        }
        else if (choice == 2) {
            if (mainProblemSearchPage(query))
                return;
        }
        else if (choice == 3) {
            return;
        }
    }
}
void mainMenuPage() {
    while (true) {
        cout << "================================\n";
        cout << "          CP WORKSPACE\n";
        cout << "================================\n\n";
        cout << "1. Template Manager\n";
        cout << "2. Daily Tracker\n";
        cout << "3. Search\n";
        cout << "4. Exit\n\n";
        cout << "================================\n";
        cout << "Choose an option: ";
        int choice;
        cin >> choice;
        if (choice == 1) {
            templateManagerPage();
        }
        else if (choice == 2) {
            dailyTrackerPage();
        }
        else if (choice == 3) {
            mainSearchPage();
        }
        else if (choice == 4) {
            return;}
        else {
            cout << "\nInvalid choice. Please try again.\n\n";
        }
    }
}
int main() {
    init();
    IndexManager.loadIndexes();

    return 0;
}