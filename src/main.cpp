#define NOMINMAX
#include <windows.h>
#include <shlobj.h>
#include <objbase.h>

#include <bits/stdc++.h>
using namespace std;
namespace fs = filesystem;

// Paths--------------------------------------------------------
fs::path WORKSPACE;
fs::path data_D()          { return WORKSPACE / "Data"; }
fs::path T_dir()     { return WORKSPACE / "Data"    / "Templates"; }
fs::path DT_dir()  { return WORKSPACE / "Data"    / "DailyTracker"; }
fs::path idx_dir()       { return WORKSPACE / "Indexes"; }
fs::path Tidx_dir()   { return WORKSPACE / "Indexes" / "Templates"; }
fs::path Didx_dir()       { return WORKSPACE / "Indexes" / "DailyTracker"; }
fs::path upsolve_dir() {return DT_dir() / "NeedToUpsolve.txt";}
fs::path categories_data() {return T_dir() / "Categories.txt";}

// Useful functions-------------------------------------------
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

// class FileSM to organize Files operations--------------------------------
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

// Init Workspace--------------------------------------------------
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
        Tidx_dir() / "Categories.txt");
    clsFileSystemManager::creatF(categories_data());
    clsFileSystemManager::creatF(
        Didx_dir() / "Days.txt");
}
// Data Modles ---------------------------------------------

// Class Problem ---------------------------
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

// Classes Day------------------------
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
class clsDayStorage {
public:
    static void saveDay(clsDay day) {
        fs::path dayDir = DT_dir() / day.getDate();

        clsFileSystemManager::createD(dayDir);

        stringstream data;

        data << day.getNextProblemId() << '\n';

        vector<clsProblem> problems = day.getProblems();

        for (clsProblem P : problems) {
            data << "PROBLEM "
                 << P.getId() << ' '
                 << P.getState() << ' ';

            if (P.getState() == "Upsolve") {
                data << quoted(P.getLink()) << '\n';
            }
            else {
                data << P.getTime() << ' '
                     << quoted(P.getLink()) << ' '
                     << quoted(P.getTopic()) << ' '
                     << quoted(P.getNotes()) << '\n';
            }
        }


        clsFileSystemManager::writeF(
            dayDir / "Day.txt",
            data.str()
        );
    }
    static bool createDay() {
        clsDay day;

        fs::path dayFile = DT_dir() / day.getDate() / "Day.txt";

        if (fs::exists(dayFile)) {
            return false;
        }

        saveDay(day);

        return true;
    }

    static clsDay loadDay(string date) {
        string content = clsFileSystemManager::readF(
            DT_dir() / date / "Day.txt"
        );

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

            if (!(row >> type >> id >> state)) continue;

            if (type != "PROBLEM") continue;

            if (state == "Upsolve") {
                if (!(row >> quoted(link))) continue;

                clsProblem P(id, link, 3);
                problems.push_back(P);
            }
            else if (state == "Accepted" || state == "Hint") {
                if (!(row >> time
                          >> quoted(link)
                          >> quoted(topic)
                          >> quoted(notes))) continue;

                int stateCode = (state == "Accepted" ? 1 : 2);

                clsProblem P(id, link, stateCode, time, topic, notes);
                problems.push_back(P);
            }
        }

        return clsDay(date, nextId, problems);
    }
};

// Classes needtoupsole-------------------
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
            if (P.getDate() == date &&
                P.getProblemId() == problemId) {
                return false;
                }
        }

        clsUpsolveReference P(date, problemId);
        Problems_.push_back(P);

        return true;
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
class clsNeedToUpsolveStorage {
public:
    static void saveNeedToUpsolve(clsNeedToUpsolve upsolve) {
        stringstream data;

        vector<clsUpsolveReference> problems = upsolve.getProblems();

        for (clsUpsolveReference P : problems) {
            data << quoted(P.getDate()) << ' '
                 << P.getProblemId() << '\n';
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

// class Daily Tracker storage---------------------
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

// Class Template-------------------------------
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

//Class category------------------------------------------------------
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

// classes Search Engine -------------------------------------------------------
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



int main() {
    init();

    return 0;
}