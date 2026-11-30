#define NOMINMAX
#include <windows.h>
#include <shlobj.h>
#include <objbase.h>
#include <bits/stdc++.h>
using namespace std;
namespace fs = filesystem;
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
    fs::create_directories(workspacePath / "Data" / "Templates");
    fs::create_directories(workspacePath / "Data" / "DailyTracker");
    fs::create_directories(workspacePath / "Indexes" / "Templates");
    fs::create_directories(workspacePath / "Indexes" / "DailyTracker");
    ofstream categoriesIndex(
        workspacePath / "Indexes" / "Templates" / "Categories.index",
        ios::binary
    );

    ofstream daysIndex(
        workspacePath / "Indexes" / "DailyTracker" / "Days.index",
        ios::binary
    );
}

int main() {
    initpr();

    return 0;
}