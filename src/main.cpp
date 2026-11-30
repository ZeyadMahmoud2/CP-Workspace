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
// class FileSM to organize Files operations
class FileSystemManager {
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
    FileSystemManager::createD(T_dir());
    FileSystemManager::createD(DT_dir());
    FileSystemManager::createD(Tidx_dir());
    FileSystemManager::createD(Didx_dir());
    FileSystemManager::creatF(upsolve_dir());
    FileSystemManager::creatF(
        Tidx_dir() / "Categories.txt"
    );
    FileSystemManager::creatF(
        Didx_dir() / "Days.txt");
}
// Data model Problem
class Problem {
private:
    int Id_;
    string Link_;
    string State_;
    int Time_ = 0;
    string Topic_, notes_;
public:
    Problem(int id, string link, int state){
        Id_ = id;
        Link_ = link;
        if (state == 1) {
            State_ = "Accepted";
        }else if (state == 2) {
            State_ = "Hint" ;
        }else {
            State_ = "Upsolve";
        }
    }
    int getId() { return Id_; }
    string getLink() { return Link_; }
    string  getState() { return State_; }
    int getTime() { return Time_; }
    string getTopic() { return Topic_; }
    string getNotes() { return notes_; }
    void setTime(int t) { Time_ = t; }
    void setTopic(string t) { Topic_ = t; }
    void setNotes(string n) { notes_ = n; }
};
int main() {
    init();
    return 0;
}