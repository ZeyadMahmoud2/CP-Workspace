
#define NOMINMAX
#include <windows.h>
#include <shlobj.h>
#include <objbase.h>

#include <bits/stdc++.h>
using namespace std;

namespace fs = filesystem;

class FileSystemManager {
public:
    static void createDirectory(const fs::path& path) {fs::create_directories(path);}
    static void createFile(const fs::path& path) {ofstream file(path, ios::binary | ios::app);}
    static string readFile(const fs::path& path) {
        ifstream file(path);
        stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }
    static void writeFile(const fs::path& path, const string& content) {
        ofstream file(path);
        file << content;
    }
    static void copyFile(const fs::path& source, const fs::path& destination) {fs::copy_file(source, destination);}
    static void renamePath(const fs::path& source, const fs::path& destination) {fs::rename(source, destination);}
    static void deleteFile(const fs::path& path) {fs::remove(path);}
    static void deleteDirectory(const fs::path& path) {fs::remove_all(path);}
};

void initpr() {

    PWSTR rawPath = nullptr;

    SHGetKnownFolderPath(
        FOLDERID_Desktop,
        0,
        nullptr,
        &rawPath
    );

    fs::path desktopPath(rawPath);
    CoTaskMemFree(rawPath);

    fs::path workspacePath = desktopPath / L"CP Workspace";
    if (fs::exists(workspacePath)) {
        return;
    }
    FileSystemManager::createDirectory(workspacePath / "Data" / "Templates");
    FileSystemManager::createDirectory(
        workspacePath / "Data" / "DailyTracker"
    );
    FileSystemManager::createDirectory(
        workspacePath / "Indexes" / "Templates"
    );
    FileSystemManager::createDirectory(
        workspacePath / "Indexes" / "DailyTracker"
    );
    FileSystemManager::createFile(
        workspacePath / "Indexes" / "Templates" / "Categories.index"
    );
    FileSystemManager::createFile(
        workspacePath / "Indexes" / "DailyTracker" / "Days.index"
    );
}

int main() {
    initpr();

    return 0;
}
